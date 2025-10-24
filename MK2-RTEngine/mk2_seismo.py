#!/usr/bin/env python3

## * Python User Control for
## * Configuration and SPM Approach Control tool for the FB_spm DSP program/GXSM2 Mk2-Pro/A810 RTE based
## * for the Signal Ranger STD/SP2 DSP board
## * 
## * Copyright (C) 2010-13 Percy Zahl
## *
## * Author: Percy Zahl <zahl@users.sf.net>
## * WWW Home: http://sranger.sf.net
## *
## * This program is free software; you can redistribute it and/or modify
## * it under the terms of the GNU General Public License as published by
## * the Free Software Foundation; either version 2 of the License, or
## * (at your option) any later version.
## *
## * This program is distributed in the hope that it will be useful,
## * but WITHOUT ANY WARRANTY; without even the implied warranty of
## * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
## * GNU General Public License for more details.
## *
## * You should have received a copy of the GNU General Public License
## * along with this program; if not, write to the Free Software
## * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.

#### get numpy, scipy:
#### sudo apt-get install python-numpy python-scipy python-matplotlib ipython ipython-notebook python-pandas python-sympy python-nose

import sys
import time

import struct
import array

from numpy import *

import math
import re


from mk2_rtengine_controlclass import *
from meterwidget import *
from scopewidget import *

import datetime
import urllib3

from influxdb import InfluxDBClient

# Setup InfluxDB Link
urllib3.disable_warnings()

influxdb_client = InfluxDBClient(host='localhost', port=8086) #, ssl=True, verify_ssl=False, username='admin', password='PI3.14159')
print(influxdb_client.get_list_database())

class RecorderDeci():
    # X: 7=time, plotting Monitor Taps 20,21,0,1
    def __init__(self, parent, gui=True):
        label = "Decimating Contineous Recorder"
        name  = "Deci Recorder"
        self.run = True

        ### connect to influxdb, check db
        ### influxdb_client.drop_database('seismo') ### PURGE ###
        dblist=influxdb_client.get_list_database()
        create_db=True
        for db in dblist:
            print (db)
            if db['name'] == 'seismo':
                create_db=False
                break
        if create_db:
            influxdb_client.create_database('seismo')
        influxdb_client.switch_database('seismo')
        ###
 
        if name not in wins:
            if gui:
                win = Gtk.Window()
                parent.wins[name] = win
                v = Gtk.HBox()
    
                #[Xsignal( Xdata, OffsetX] = parent.mk2rte.query_module_signal_input(DSP_SIGNAL_SCOPE_SIGNAL1_INPUT_ID)
                #[Ysignal, Ydata, OffsetY] = parent.mk2rte.query_module_signal_input(DSP_SIGNAL_SCOPE_SIGNAL2_INPUT_ID)
    
                scope = Oscilloscope( Gtk.Label(), v, "XT", label)
                scope.scope.set_subsample_factor (256)
                scope.scope.set_wide (True)
                scope.show()
                scope.set_chinfo(["CH1 AccZ", "CH2 VelZ", "CH2 AccX", "CH4 VelX"])
                #scope.set_chinfo([Xsignal[SIG_NAME], Ysignal[SIG_NAME]])
                #scope.set_scale ( { signalV[SIG_UNIT]: "V", "Temp": "K" })
    
                win.add(v)
    
                table = Gtk.Table(n_rows=16, n_columns=2)
                v.pack_start (table, True, True, 0)
                tr=0
                c=0

                lab = Gtk.Label( label="CH1: AccZ on IN0, Scale in 1mg/div")

                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.M1scale = Gtk.Entry()
                self.M1scale.set_text("0.1")
                table.attach(self.M1scale, c, c+1, tr, tr+1)
                tr=tr+1
                
                lab = Gtk.Label( label="CH2: VelZ, Scale in 1um/s/div")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.M2scale = Gtk.Entry()
                self.M2scale.set_text("0.01")
                table.attach(self.M2scale, c, c+1, tr, tr+1)
                tr=tr+1
                
                lab = Gtk.Label( label="CH3: AccX on IN1, Scale in 1mg/div")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.M3scale = Gtk.Entry()
                self.M3scale.set_text("0.1")
                table.attach(self.M3scale, c, c+1, tr, tr+1)
                tr=tr+1
                
                lab = Gtk.Label( label="CH4: VelX, Scale in 1um/s/div")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.M4scale = Gtk.Entry()
                self.M4scale.set_text("0.01")
                table.attach(self.M4scale, c, c+1, tr, tr+1)
                tr=tr+1
            
                lab = Gtk.Label( label="Threshold Always")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.T1 = Gtk.Entry()
                self.T1.set_text("0.2")
                table.attach(self.T1, c, c+1, tr, tr+1)
                tr=tr+1
                
                lab = Gtk.Label( label="Auto Threshold Factor")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.TA = Gtk.Entry()
                self.TA.set_text("1.5")
                table.attach(self.TA, c, c+1, tr, tr+1)
                tr=tr+1

                lab = Gtk.Label( label="CH0 Offset Manual")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.CH0_Off = Gtk.Entry()
                self.CH0_Off.set_text("0.0")
                table.attach(self.CH0_Off, c, c+1, tr, tr+1)
                tr=tr+1
                
                lab = Gtk.Label( label="CH1 Offset Manual")
                table.attach(lab, c, c+1, tr, tr+1)
                tr=tr+1
                self.CH1_Off = Gtk.Entry()
                self.CH1_Off.set_text("0.0")
                table.attach(self.CH1_Off, c, c+1, tr, tr+1)
                tr=tr+1

            self.rec_long = zeros(4096*10)
            self.r_di = 4095
            self.rec1_long = zeros(4096*10)
            self.r1_di = 4095
            self.lastevent = parent.mk2rte.read_recorder_deci (4096, 0, "", True)
            self.lasteventvel = self.lastevent
            self.logfile = '' #'mk2rte_S0_py_recorder_deci256.log'
            self.logcount = 5
            self.count = 100


            self.maxlist  = ones(256)*0.1
            self.maxlist1 = ones(256)*0.1
            self.thauto  = 0.2
            self.thauto1 = 0.2
            self.thi = 0
            self.thi1 = 0

            self.event_tics = 5*60

            self.t_last=[datetime.datetime.utcnow(), datetime.datetime.utcnow()]
            self.t_last_ft=[datetime.datetime.utcnow(), datetime.datetime.utcnow()]
            self.t2_last_ft=[datetime.datetime.utcnow(), datetime.datetime.utcnow()]

            def update_recorder():
                m1th  = 0.3
                m1tha = 1.5

                if gui:
                    try:
                        m1scale_div = float(self.M1scale.get_text())
                    except ValueError:
                        m1scale_div = 1.0
                        
                    try:
                        m2scale_div = float(self.M2scale.get_text())
                    except ValueError:
                        m2scale_div = 1.0
    
                    try:
                        m3scale_div = float(self.M3scale.get_text())
                    except ValueError:
                        m3scale_div = 1.0
    
                    try:
                        m4scale_div = float(self.M4scale.get_text())
                    except ValueError:
                        m4scale_div = 1.0
    
                    try:
                        m1th = float(self.T1.get_text())
                    except ValueError:
                        m1th = 0.0
    
                    try:
                        m1tha = float(self.TA.get_text())
                    except ValueError:
                        m1tha = 1.1
    
                    try:
                        ch0_off = float(self.CH0_Off.get_text())
                    except ValueError:
                        ch0_off = 0.0
                    try:
                        ch1_off = float(self.CH1_Off.get_text())
                    except ValueError:
                        ch1_off = 0.0
    

                dec_norm = 1.0
                dscale = 10./(dec_norm*32768.) 
                    
                rec  = dscale*(parent.mk2rte.read_recorder_deci (4096, 0, self.logfile)-ch0_off)
                r_di = parent.mk2rte.read_recorder_get_deci_pos ()
                rec1 = dscale*(parent.mk2rte.read_recorder_deci (4096, 1)-ch1_off)
                r1_di = parent.mk2rte.read_recorder_get_deci_pos ()
                if r_di - self.r_di > 0:
                    n_new = r_di - self.r_di 
                else:
                    n_new = r_di + (4096-self.r_di)
                tmp_new = rec[-n_new:]
                tmp_old = self.rec_long[n_new:]
                #print (n_new)
                #print (tmp_new)
                #print (tmp_old)
                self.rec_long = concatenate((tmp_old, tmp_new), axis=0)

                if r1_di - self.r1_di > 0:
                    n_new = r1_di - self.r1_di 
                else:
                    n_new = r1_di + (4096-self.r1_di)
                tmp_new = rec1[-n_new:]
                tmp_old = self.rec1_long[n_new:]
                self.rec1_long = concatenate((tmp_old, tmp_new), axis=0)

                self.r_di = r_di
                self.r1_di = r1_di
                if rec.size != 4096:
                    print ("rec buffer size error. size=", rec.size)
                    return self.run
                        
                acc  = rec ## in mg  ------  [1000 V/g] 1V = 1mg ** MATCH PREAMPLIFIER SETTING
                acc1 = rec1
                if abs(acc.max()) < 9.0:
                    dt = 256.0/150000
                    vel = vel_integrate_acc (acc, dt)
                    vel1 = vel_integrate_acc (acc1, dt)
                    vel_l = vel_integrate_acc (self.rec_long, dt)
                    vel1_l = vel_integrate_acc (self.rec1_long, dt)
                else:
                    print ("Data error. ", abs(acc.max()) , abs(acc1.max()) ," Signal overload detected. Skipping.")
                    return self.run ## skip, data error

                if gui:
                    if self.lv:
                        scope.set_data (self.rec_long/m1scale_div, vel_l/m2scale_div, self.rec1_long/m3scale_div, vel1_l/m4scale_div)
                    else:
                        scope.set_data (rec/m1scale_div, vel/m2scale_div, rec1/m3scale_div, vel1/m4scale_div)
    
                if m1th >= 0.0:
                    ma = acc[-512:].max()
                    mi = acc[-512:].min()
                    ma1 = acc1[-512:].max()
                    mi1 = acc1[-512:].min()
                    peak = max(abs(ma), abs(mi))
                    peak1 = max(abs(ma1), abs(mi1))
                    
                    t=datetime.datetime.utcnow()

                    if gui:
                        scope.set_info(["max: "+str(ma), "min: "+str(mi), "thauto: "+str(self.thauto), "thauto1: "+str(self.thauto1)])
                    
                    if peak < 9.0 and peak1 < 9.0:
                        self.maxlist[self.thi]=peak
                        self.thi = (self.thi+1)%256
                        self.thauto = median(self.maxlist)*m1tha

                        self.maxlist1[self.thi1]=peak1
                        self.thi1 = (self.thi1+1)%256
                        self.thauto1 = median(self.maxlist1)*m1tha
                    
                        if peak >= m1th or peak >= self.thauto or peak1 >= m1th or peak1 >= self.thauto1 or self.logcount > 0:
                            #print(self.maxlist)
                            #print(sort(self.maxlist))
                            print (t, "### Auto Threashold " + str(self.thauto) + ", ",  str(self.thauto1) + " Triggered at: " + str(t) + " max: "+str(ma) + " min: "+str(mi) + " #" + str(self.logcount)+"\n")
                            if self.logcount > 0:
                                n=1024
                            else:
                                n=4096
                            #print ('pushing to influxdb...')
                            #print ('CH0-Z', acc.size, acc, vel.size, vel)
                            self.log_event_data (0, t, ma, mi, vel.max(), acc[-n:], vel[-n:], dt, self.thauto, 2)
                            self.log_rft_data (0, t, dt, acc, vel)
                            self.log_rft_data (0, t, dt, self.rec_long, vel_l, 100, 'rft_vlf_data')
                            ##def log_rft_data (self, ch, t, dt, acc, vel, Fdiv=2, name='rft_data'):
                            #print ('CH1-X', acc1.size, acc1, vel1.size, vel1)
                            self.log_event_data (1, t, ma1, mi1, vel1.max(), acc1[-n:], vel1[-n:], dt, self.thauto1, 2)
                            self.log_rft_data (1, t, dt, acc1, vel1)
                            self.log_rft_data (1, t, dt, self.rec1_long, vel1_l, 100, 'rft_vlf_data')
                            #print ('done.')
                        else:
                            self.event_tics = self.event_tics-1
                            if self.event_tics < 1:
                                self.event_tics = 5*60
                                print ('pushing time stamp to influxdb...')
                                self.log_event_only (0, t, peak, mi, vel.max(), self.thauto)
                                self.log_event_only (1, t, peak1, mi1, vel1.max(), self.thauto1)
                                print ('done.')
                                
                        if peak > m1th or peak >= self.thauto or peak1 >= m1th or peak1 >= self.thauto1:
                            if 0:
                                self.logfile = 'mk3_S0_py_recorder_deci256.log'
                                if m1th > 0.0 and self.logcount == 0:
                                    with open(self.logfile, "a") as recorder:
                                            recorder.write("### Threashold Triggered at: " + str(t) + " max: "+str(ma) + " min: "+str(mi) + "\n")
                                            self.count = 0
                                            self.lastevent = acc
                                            self.lasteventvel = vel
                            else:
                                self.logfile = ''
                                if m1th > 0.0 and self.logcount == 0:
                                    self.lastevent = acc
                                    self.lasteventvel = vel
                                    self.count = 0
                            self.logcount = 25*5
                            self.count = self.count + 1
                            if self.count == 24:
                                    self.lastevent = rec
                            if gui:
                                scope.set_flash ("Threashold Detected, Recording... " + str(self.count))
                            print ('Threashold Detected, Recording... ' + str(self.count))
                        else:
                            if self.logcount > 0:
                                    self.logcount = self.logcount - 1
                                    if gui:
                                        scope.set_flash ("Threashold Detected, Recording... " + str(self.logcount))
                                    print ('Threashold Detected, Recording... ' + str(self.count))
                                    #scope.set_data_with_uv (rec/m1scale_div, vel/m2scale_div, zeros(0), self.lastevent/m3scale_div, self.lasteventvel/m4scale_div)
                            else:
                                    if self.logfile != '':
                                            self.logfile = ''
                                            #scope.set_data_with_uv (rec/m1scale_div, vel/m2scale_div, zeros(0), zeros(0), zeros(0))
                return self.run

            def vel_integrate_acc (acc, dt):
                vel = zeros(acc.size)  ## in mm/s
                vint=0.0
                om = sum(acc, axis=0)/acc.size  # floating actual zero or center value
                i=0
                for a in acc:
                    om = om*0.99+0.01*a ## low pass
                    vint = vint + 9.807*(a-om)*dt
                    vel[i] = vint
                    i=i+1
                return vel

            def stop_recorder (win, event=None):
                print (("STOP, hide."))
                win.hide()
                self.run = False
                return True
    
            def toggle_run_recorder (b):
                if self.run:
                    self.run = False
                    self.run_button.set_label("RUN REC")
                    scope.set_flash ("Stopped.")
                else:
                    self.run = True
                    self.run_button.set_label("STOP REC")
                    scope.set_flash ("Starting...")
                    GLib.timeout_add (500, update_recorder)
    
            def toggle_long_view (b):
                if self.lv:
                    self.lv = False
                    self.long_button.set_label("SHORT 10s")
                    scope.set_flash ("SHORT View Mode ON")
                else:
                    self.lv = True
                    self.long_button.set_label("LONG 100s")
                    scope.set_flash ("LONG View Mode ON")
                    
            if gui:
                self.run_button = Gtk.Button(label="STOP REC")
                self.run_button.connect("clicked", toggle_run_recorder)
                table.attach(self.run_button, 0, 1, tr, tr+1)
                tr=tr+1
    
                self.lv = False
                self.long_button = Gtk.Button(label="SHORT VIEW")
                self.long_button.connect("clicked", toggle_long_view)
                table.attach(self.long_button, 0, 1, tr, tr+1)
                tr=tr+1
    
                self.run = False
                win.connect("delete_event", stop_recorder)
                toggle_run_recorder (self.run_button)
            
                parent.wins[name].show_all()
            else:
                print ("Running Rec Deci forever")
                while True:
                    update_recorder()
                    time.sleep(0.2)


    def get_id (self, ch):
        if ch == 0:
            return "Z-1L39"
        elif ch == 1:
            return "X-1L39"
        else:
            return "Z-10264"
        
    def log_event_only (self, ch, t, max, min, velmax, thauto):
        json_body = [
            {
                "measurement": "event",
                "tags": {
                    "user": "percy",
                    "accId": self.get_id (ch)
                },
                "time": str(t),
                "fields": {
                    "max": max,
                    "min": min,
                    "velmax": velmax,
                    "thauto": thauto
                }
            }
        ]
        influxdb_client.write_points(json_body)
                
    def log_event_data (self, ch, t, max, min, velmax, acc, vel, dt, thauto, decimation=16):
        json_body = [
            {
                "measurement": "event",
                "tags": {
                    "user": "percy",
                    "accId": self.get_id (ch)
                },
                "time": str(t),
                "fields": {
                    "max": max,
                    "min": min,
                    "velmax": velmax,
                    "thauto": thauto
                }
            }
        ]
        t = t - datetime.timedelta(seconds=dt*acc.size)
        deci=0
        for a,v in zip(acc, vel):
            t = t + datetime.timedelta(seconds=dt)
            if deci==0:
                am = a
                vm = abs(v)
            deci=deci+1
                        
            if abs(a) < 10.0:
                am = am*0.8+0.2*a
            if abs(v) < 10.0:
                vm = vm*0.8+0.2*abs(v)
                            
            if deci >= decimation and self.t_last[ch] < t:
                deci = 0
                json_body.append({
                    "measurement": "data",
                    "tags": {
                        "user": "percy",
                        "accId": self.get_id (ch)
                    },
                    "time": str(t),
                    "fields": {
                        "acc": am,
                        "vel": vm
                    }
                })
        influxdb_client.write_points(json_body)
        self.t_last[ch] = t

    def log_rft_data (self, ch, t, dt, acc, vel, Fdiv=2, name='rft_data'):
        if Fdiv == 2:
            if t < self.t_last_ft[ch]+datetime.timedelta(seconds=acc.size*dt):
                return
            self.t_last_ft[ch]=t
        else:
            if t < self.t2_last_ft[ch]+datetime.timedelta(seconds=acc.size*dt):
                return
            self.t2_last_ft[ch]=t
            
        HW = hanning(acc.size)
        acc_rft = abs(fft.rfft(HW*acc))/acc.size
        acc_rft = acc_rft[1:int(acc.size/2)+1]
        vel_rft = abs(fft.rfft(HW*vel))/vel.size
        vel_rft = vel_rft[1:int(vel.size/2)+1]

        N  = acc.size/2
        freqs = arange(0,N)/N/dt/2
                
        json_body = []
        i1=0
        iN=1
        NN=128
        NP=int(N/Fdiv)
        lb=1.025
        iNN=lb**NN
        for i in range(0,NN):
            i2=int(NP*(iN-1)/iNN)
            json_body.append({
                "measurement": name,
                "tags": {
                    "user": "percy",
                    "accId": self.get_id (ch),
                    "frq": '{:05.1f}'.format(freqs[int((i1+i2)/2)])
                },
                "time": str(t-datetime.timedelta(seconds=2048*dt)),
                "fields": {
                    "mag_acc": acc_rft[i1:i2+1].max(),
                    "mag_vel": vel_rft[i1:i2+1].max()
                }
            })
            iN=iN*lb
            i1=i2
        influxdb_client.write_points(json_body)

    
class DiodeTPlotter():
    # X: 7=time, plotting Monitor Taps 20,21,0,1
    def __init__(self, parent, length = 3600., taps=[7,1], samplesperpage=3600):
        self.monitor_taps = taps
    
        [value, uv, signalV] = parent.mk2rte.get_monitor_signal (self.monitor_taps[1])
    
        label = "Diode Temp Plotter -- Monitor Indexes 1 (MIX IN 1)"
        name  = "Diode Temp Plotter"
    
        if name not in wins:
            win = Gtk.Window()
            parent.wins[name] = win
            v = Gtk.HBox()
    
            self.pos      = 0
            self.span     = length
            self.points   = samplesperpage
            self.dt       = self.span/self.points
            self.Time = zeros (self.points)
            self.Tap4 = zeros (self.points)
    
            self.t0 = parent.mk2rte.get_monitor_data (self.monitor_taps[0])
    
            scope = Oscilloscope( Gtk.Label(), v, "XT", label)
            scope.set_scale ( { signalV[SIG_UNIT]: "V", "Temp": "K" } )
            scope.set_chinfo(["TEMP","MONV"])
            scope.set_flash ("configure CH4 via Signal Monitor: t, CH4:=" + str(self.monitor_taps[1]))
    
            win.add(v)
    
            table = Gtk.Table(n_rows=4, n_columns=2)
            v.pack_start (table, True, True, 0)
    
            tr=0
            c=0
    
            lab = Gtk.Label( label="CH1: Diode T in K")
            table.attach(lab, c, c+1, tr, tr+1)
            tr=tr+1
            self.M3scale = Gtk.Entry()
            self.M3scale.set_text("1.0")
            table.attach(self.M3scale, c, c+1, tr, tr+1)
            tr=tr+1
            
            lab = Gtk.Label( label="CH2: %s"%signalV[SIG_NAME] + ", Scale in %s/div"%signalV[SIG_UNIT])
            table.attach(lab, c, c+1, tr, tr+1)
            tr=tr+1
            self.M4scale = Gtk.Entry()
            self.M4scale.set_text("0.1")
            table.attach(self.M4scale, c, c+1, tr, tr+1)
            tr=tr+1
    
            tr = 0
            c = 1
            self.laby0 = Gtk.Label( label="Offset in K")
            table.attach(self.laby0, c, c+1, tr, tr+1)
            tr=tr+1
            self.M3off = Gtk.Entry()
            self.M3off.set_text("0")
            table.attach(self.M3off, c, c+1, tr, tr+1)
            tr=tr+1
    
            self.laby0 = Gtk.Label( label="Offset in V, 1.40K = 1.69812V")
            table.attach(self.laby0, c, c+1, tr, tr+1)
            tr=tr+1
            self.M4off = Gtk.Entry()
            self.M4off.set_text("1.69812")
            table.attach(self.M4off, c, c+1, tr, tr+1)
            tr=tr+1
            
            c=0
            lab = Gtk.Label( label="Page length in s \n per "+str(self.points)+" samples")
            table.attach(lab, c, c+1, tr, tr+1)
            tr=tr+1
            self.Il = Gtk.Entry()
            self.Il.set_text("%d"%self.span)
            table.attach(self.Il, c, c+1, tr, tr+1)
    
            self.xdc = 0.
            self.ydc = 0.
    
            def update_plotter():
    
                if self.pos >= self.points:
                    #self.run = False
                    #self.run_button.set_label("RESTART")
                    self.pos = 0
                                  
                    save ("plotter_dt-"+str(self.t0), self.Time)
                    save ("plotter_dv-"+str(self.t0), self.TapV)
                    save ("plotter_dk-"+str(self.t0), self.TapK)
                    scope.set_flash ("Saved: plotter_t#-"+str(self.t0))
                    # auto loop
                    self.t0 = parent.mk2rte.get_monitor_data (self.monitor_taps[0])
                    
                n = self.pos
                self.pos = self.pos+1
    
                t = parent.mk2rte.get_monitor_data (self.monitor_taps[0])
                t = (t-self.t0) / 150000.
                self.Time[n] = t
                
                [value, uv, signalV] = parent.mk2rte.get_monitor_signal_median (self.monitor_taps[1])
                self.TapV[n] = uv
                self.TapK[n] = v2k(uv)
    
                if n == 0:
                    print ("plotter data signals:")
                    print (signalV)
                    scope.set_chinfo(["Diode Temp in K", "Diode Volts"])
    
                print (n, t, uv, v2k(uv))
                
                try:
                    m3scale_div = float(self.M3scale.get_text())
                except ValueError:
                    m3scale_div = 1
    
                try:
                    m4scale_div = float(self.M4scale.get_text())
                except ValueError:
                    m4scale_div = 1
    
                try:
                    m3off = float(self.M3off.get_text())
                except ValueError:
                    m3off = 0
                    
                try:
                    m4off = float(self.M4off.get_text())
                except ValueError:
                    m4off = 0
                    
                scope.set_scale ( { 
                        "Temp"   : "[ {:.3f} K ]  {:g} K".format(v2k(uv),m3scale_div), 
                        "DVolt:" : "[ {:.4f} V ]  {:g}".format(uv,m4scale_div), 
                        "time: " : "{:g} s".format(self.span/20.)
                        })
    
                ### def set_data (self, Xd, Yd, Zd=zeros(0), XYd=[zeros(0), zeros(0)]):
    
                #  if t > self.span:
                #    td = 20. * (self.Time-t+self.span)/self.span
                # else:
                td = -10. + 20. * self.Time/self.span
                tk = -(self.TapK - m3off) / m3scale_div 
                tv = -(self.TapV - m4off) / m4scale_div 
                #scope.set_data (zeros(0), zeros(0), zeros(0), XYd=[td, t1])
                #scope.set_data (t1, t2, zeros(0), XYd=[td, t1])
                scope.set_data_with_uv (tk, tv, zeros(0), zeros(0))
    
                return self.run
    
            def stop_update_plotter (win, event=None):
                print ("STOP, hide.")
                win.hide()
                self.run = False
                save ("plotter_dt-"+str(self.t0), self.Time)
                save ("plotter_dv-"+str(self.t0), self.TapV)
                save ("plotter_dk-"+str(self.t0), self.TapK)
                scope.set_flash ("Saved: plotter_dt#-"+str(self.t0))
                return True
    
            def toggle_run_plotter (b):
                if self.run:
                    self.run = False
                    self.run_button.set_label("RUN PLOTTER")
                    save ("plotter_dt-"+str(self.t0), self.Time)
                    save ("plotter_dv-"+str(self.t0), self.TapV)
                    save ("plotter_dk-"+str(self.t0), self.TapK)
                    scope.set_flash ("Saved: plotter_dt#-"+str(self.t0))
                else:
                    self.run = True
                    self.run_button.set_label("STOP PLOTTER")
                    self.t0 = parent.mk2rte.get_monitor_data (self.monitor_taps[0])
                    self.pos      = 0
                    self.span = float (self.Il.get_text())
                    self.dt   = self.span/self.points
                    self.Time = zeros (self.points)
                    [value, uv, signalV] = parent.mk2rte.get_monitor_signal (self.monitor_taps[1])
                    self.TapV = zeros (self.points)+uv
                    self.TapK = zeros (self.points)+v2k(uv)
                    GLib.timeout_add (int (self.dt*1000.), update_plotter)
    
            self.run_button = Gtk.Button("STOP TUNE")
            self.run_button.connect("clicked", toggle_run_plotter)
            table.attach(self.run_button, 1, 2, tr, tr+1)
    
            self.run = False
            win.connect("delete_event", stop_update_plotter)
            toggle_run_plotter (self.run_button)
            
        parent.wins[name].show_all()



################################################################################
# CONFIGURATOR MAIN MENU/WINDOW
################################################################################

class Mk2_Configurator:
    def __init__(self, nogtk=False):
        self.mk2rte = RTEcontrol (0)
        self.vector_index = 0

        if nogtk:
            print ("starting GUI less")
            decirecorder = RecorderDeci (self, False)
            print ("terminated.")
            
        if self.mk2rte.status () == 0:
            buttons = {
                "No MK2 found": self.dummy
            }
        else :
            #self.mk2rte.read_configurations ()
    
            buttons = {
            "A810 AD/DA Monitor": self.create_A810_ADDA_monitor,
            #"A810 Wave Generator": self.wave_generator,
            #"Signal+DSP Manager": self.create_signal_manager,
            #"Signal Oscilloscope": self.create_oscilloscope_app,
            #"Signal Plotter": self.create_signalplotter_app,
            #"Diode Temp Plotter": self.create_diodetplotter_app,
            "Deci Recorder App": self.create_recorder_app,
            }
        
        win = Gtk.Window()
        win.set_name("main window")
        #win.set_size_request(260, 440)
        win.connect("destroy", self.destroy)
        win.connect("delete_event", self.destroy)
    
        box1 = Gtk.VBox()
        win.add(box1)
        scrolled_window = Gtk.ScrolledWindow()
        scrolled_window.set_border_width(5)
        box1.pack_start(scrolled_window, True, True, 0)
        box2 = Gtk.VBox()
        box2.set_border_width(5)
        scrolled_window.add_with_viewport(box2)
    
        lab = Gtk.Label("SR dev:" + self.mk2rte.sr_path ())
        box2.pack_start(lab, True, True, 0)
        lab = Gtk.Label(self.mk2rte.get_spm_code_version_info())
        box2.pack_start(lab, True, True, 0)
    
        bk = buttons.keys()
        for appname in sorted(bk):
            print (appname)
            button = Gtk.Button(label=appname)
    
            if buttons[appname]:
                button.connect ("clicked", buttons[appname])
            else:
                button.set_sensitive (False)
            box2.pack_start (button, True, True, 0)
    
        separator = Gtk.HSeparator()
        box1.pack_start (separator, False, True, 0)
    
        box2 = Gtk.VBox()
        box1.pack_start (box2, False, True, 0)
        button = Gtk.Button (label='Close and Quit')
        button.connect ("clicked", self.do_exit)
        box2.pack_start (button, True, True, 0)
        win.show_all ()
        win.set_size_request(200,400)
    
        self.wins = {}

    def do_exit (self, button):
        Gtk.main_quit()

    def destroy (self, *args):
        Gtk.main_quit()
 

    def dummy(self, _button):
        return
        
    def create_oscilloscope_app (self, _button):
        kao = SignalScope (self)

    def create_signalplotter_app (self, _button):
        ##### SignalPlotter __init__ (self, parent, length = 300., taps=[7,20,21,0,1], samplesperpage=2000):

        ## may customize defaults using this line:
        ## sigplotter = SignalPlotter (self, 300, [7,20,21,0,1], 2000)
        sigplotter = SignalPlotter (self)
    
    def create_recorder_app (self, _button):
        decirecorder = RecorderDeci (self)

    def create_diodetplotter_app (self, _button):
        dtplotter = DiodeTPlotter (self)
        
    def configure_rt(self, bnt, pid):
        pname  = Gtk.Label(dsp_rt_process_name[pid])
        flags = self.mk2rte.get_task_control_entry(adr_statemachine_rt_task_control, ii_statemachine_rt_task_control_flags, pid)
        label = Gtk.Label("Set Flags:")
        dialog = Gtk.Dialog(title="Adjust RT{:03d} Task".format(pid), transient_for=self.dsp_man_win, flags=0)
        dialog.add_buttons (Gtk.STOCK_CANCEL, Gtk.ResponseType.CANCEL, Gtk.STOCK_OK, Gtk.ResponseType.OK)

        dialog.vbox.pack_start(pname, True, True, 0)
        pname.show()
        hb = Gtk.HBox()
        dialog.vbox.pack_end(hb, True, True, 0)
        hb.show()
        hb.pack_start(label, True, True, 0)
        label.show()
        cb_active = Gtk.RadioButton.new_with_label_from_widget(None, label="Active")
        hb.pack_end(cb_active, True, True, 0)
        cb_active.show()
        cb_odd = Gtk.RadioButton.new_with_label_from_widget(cb_active,  label="Odd")
        hb.pack_end(cb_odd, True, True, 0)
        cb_odd.show()
        cb_even = Gtk.RadioButton.new_with_label_from_widget(cb_active,  label="Even")
        hb.pack_end(cb_even, True, True, 0)
        cb_even.show()
        cb_sleep = Gtk.RadioButton.new_with_label_from_widget(cb_active,  label="Sleep")
        hb.pack_end(cb_sleep, True, True, 0)
        cb_sleep.show()

        if flags & 0x10:
            cb_active.set_active(True)
        elif flags & 0x20:
            cb_odd.set_active(True)
        elif flags & 0x40:
            cb_even.set_active(True)
        else:
            cb_sleep.set_active(True)
            
        response = dialog.run()
        dialog.destroy()
        
        if response == Gtk.ResponseType.OK:
            if cb_active.get_active():
                self.mk2rte.configure_rt_task(pid, "active")
            elif cb_odd.get_active():
                self.mk2rte.configure_rt_task(pid, "odd")
            elif cb_even.get_active():
                self.mk2rte.configure_rt_task(pid, "even")
            elif cb_sleep.get_active():
                self.mk2rte.configure_rt_task(pid, "sleep")
            
    def id_process_list_update(self, _labpid, _tn, _ti, _tmr_frq, _ne, _flags, pid):
        flags = self.mk2rte.get_task_control_entry(ii_statemachine_id_task_control, ii_statemachine_id_task_control_flags, pid)
        if flags == 0:
            _labpid.set_markup("<span color='grey'>ID{:03d}</span>".format(pid+1))
            _flags.set_markup("<span color='grey'>INACTIVE</span>")
        else:
            if flags & 0x10:
                _labpid.set_markup("<span color='blue'>ID{:03d}</span>".format(pid+1))
                _flags.set_markup("<span color='blue'>ALWAYS</span>")
            elif flags & 0x20:
                _labpid.set_markup("<span color='green'>ID{:03d}</span>".format(pid+1))
                _flags.set_markup("<span color='green'>TIMER</span>")
            elif flags & 0x40:
                _labpid.set_markup("<span color='yellow'>ID{:03d}</span>".format(pid+1))
                _flags.set_markup("<span color='yellow'>CLOCK</span>")
            else:
                _labpid.set_markup("<span color='red'>ID{:03d}</span>".format(pid+1))
                _flags.set_markup("<span color='red'>???</span>")
                
        _tn.set_text("{:10d}".format(self.mk2rte.get_task_control_entry(ii_statemachine_id_task_control, ii_statemachine_id_task_control_time_next, pid)))
        interval = self.mk2rte.get_task_control_entry(ii_statemachine_id_task_control, ii_statemachine_id_task_control_interval, pid)
        _ti.set_text("{:10d}".format(interval))
        if interval > 0:
            _tmr_frq.set_text("{:g}Hz".format(150000./interval)+" {:g}ms".format(interval/150.))
        else:
            _tmr_frq.set_text("-")
        _ne.set_text("{:10d}".format(self.mk2rte.get_task_control_entry(ii_statemachine_id_task_control, ii_statemachine_id_task_control_n_exec, pid)))
        return 1

    def configure_id(self, btn, pid):
        pname  = Gtk.Label(dsp_id_process_name[pid])
        flags = self.mk2rte.get_task_control_entry(ii_statemachine_id_task_control, ii_statemachine_id_task_control_flags, pid)
        label = Gtk.Label("Set flags:")
        dialog = Gtk.Dialog(title="Adjust ID{:03d} Task".format(pid+1), transient_for=self.dsp_man_win, flags=0)
        dialog.add_buttons (Gtk.STOCK_CANCEL, Gtk.ResponseType.CANCEL, Gtk.STOCK_OK, Gtk.ResponseType.OK)

        dialog.vbox.pack_start(pname, True, True, 0)
        pname.show()
        hb = Gtk.HBox()
        dialog.vbox.pack_end(hb, True, True, 0)
        hb.show()
        hb.pack_start(label, True, True, 0)
        label.show()
        cb_always = Gtk.RadioButton.new_with_label_from_widget(None, label="Always")
        hb.pack_end(cb_always, True, True, 0)
        cb_always.show()
        cb_timer = Gtk.RadioButton.new_with_label_from_widget(cb_always, label="Timer")
        hb.pack_end(cb_timer, True, True, 0)
        cb_timer.show()
        cb_clock = Gtk.RadioButton.new_with_label_from_widget(cb_always, label="Clock")
        hb.pack_end(cb_clock, True, True, 0)
        cb_clock.show()
        cb_sleep = Gtk.RadioButton.new_with_label_from_widget(cb_always, label="Sleep")
        hb.pack_end(cb_sleep, True, True, 0)
        cb_sleep.show()

        if flags & 0x10:
            cb_always.set_active(True)
        elif flags & 0x20:
            cb_timer.set_active(True)
        elif flags & 0x40:
            cb_clock.set_active(True)
        else:
            cb_sleep.set_active(True)
            
        response = dialog.run()
        dialog.destroy()
        
        if response == Gtk.ResponseType.OK:
            if cb_always.get_active():
                self.mk2rte.configure_id_task(pid, "always")
            elif cb_timer.get_active():
                self.mk2rte.configure_id_task(pid, "timer")
            elif cb_clock.get_active():
                self.mk2rte.configure_id_task(pid, "clock")
            elif cb_sleep.get_active():
                self.mk2rte.configure_id_task(pid, "sleep")

    def rtc_get(self, param):
        return self.mk2rte.get_rtos_parameter (param)
    
    def rt_dsprtosinfo_update(self, labtimestructs):
        self.load = 0.9*self.load + 0.1*self.rtc_get (ii_statemachine_DataProcessTime)/self.rtc_get (ii_statemachine_DataProcessReentryTime)
        d = int((self.rtc_get (ii_statemachine_DSP_minutes)-1)/(24*60))
        h = int((self.rtc_get (ii_statemachine_DSP_minutes)-1)/60 - 24*d);
        m = int((self.rtc_get (ii_statemachine_DSP_minutes)-1) - 24*60*d - h*60)
        s = 59 - self.rtc_get (ii_statemachine_DSP_seconds)
        labtimestructs.set_text("DSP TIME STRUCTS: DP TICKS {:10d}   {:10d}s   {:10d}m   {:02d}s\n"
                    .format(self.rtc_get (ii_statemachine_DSP_time),
                        self.rtc_get (ii_statemachine_DSP_seconds),
                        self.rtc_get (ii_statemachine_DSP_minutes)-1,
                        self.rtc_get (ii_statemachine_DSP_seconds))
                    +"DSP STATUS up  {:d} days {:d}:{:02d}:{:02d}, Average Load: {:g}\n".format(d,h,m,s, self.load)
                    +"DP Reentry Time:  {:10d}  Earliest: {:10d}  Latest:  {:10d}\n"
                    .format(
                        self.rtc_get (ii_statemachine_DataProcessReentryTime),
                        self.rtc_get (ii_statemachine_DataProcessReentryPeak & 0xffff),
                        self.rtc_get (ii_statemachine_DataProcessReentryPeak >> 16))
                    +"DP Time: {:10d}  Max: {:10d}  Idle Max: {:10d} Min: {:10d}\n"
                    .format(
                        self.mk2rte.get_task_control_entry_task_time(ii_statemachine_rt_task_control, 0),
                        self.mk2rte.get_task_control_entry_peak_time(ii_statemachine_rt_task_control, 0),
                        self.rtc_get (ii_statemachine_IdleTime_Peak >> 16),
                        self.rtc_get (ii_statemachine_IdleTime_Peak & 0xffff))
                    +"DP Continue Time Limit: {:10d}".format(self.rtc_get (ii_statemachine_DP_max_time_until_abort))
        )
        return 1
    # build offset editor dialog
    def create_A810_ADDA_monitor(self, _button):
        name="A810/A16 AD/DA Monitor"
        if name not in wins:
            win = Gtk.Window()
            self.wins[name] = win
            #win.connect("delete_event", self.delete_event)

            box1 = Gtk.VBox()
            win.add(box1)

            box2 = Gtk.VBox()
            box2.set_border_width(5)
            box1.pack_start(box2, True, True, 0)

            table = Gtk.Table(n_rows=6, n_columns=17)
            box2.pack_start(table, False, False, 0)

            r=0
            lab = Gtk.Label( label="A810 Channels")
            table.attach (lab, 0, 1, r, r+1)

            lab = Gtk.Label( label="AD-IN Reading")
            lab.set_alignment(1.0, 0.5)
            table.attach (lab, 2, 3, 0, 1)

            lab = Gtk.Label( label="DA-OUT Reading")
            lab.set_alignment(1.0, 0.5)
            table.attach (lab, 6, 7, r, r+1)

            level_max = 10000. # mV
            level_fac = 0.305185095 # mV/Bit

            r = r+1
            separator = Gtk.HSeparator()
            separator.show()
            table.attach (separator, 0, 7, r, r+1)

            r = r+1
            # create table for CH0..7 in/out reading, hook tabs
            for tap in range(0, self.mk2rte.analog_channels):
                lab = Gtk.Label( label="CH-"+str(tap))
                table.attach (lab, 0, 1, r, r+1)

                labin = Gtk.Label(label="+####.# mV")
                labin.set_alignment(1.0, 0.5)
                table.attach (labin, 2, 3, r, r+1)

                labout = Gtk.Label(label="+####.# mV")
                labout.set_alignment(1.0, 0.5)
                table.attach (labout, 6, 7, r, r+1)

                GLib.timeout_add(80, self.A810_reading_update, labin.set_text, labout.set_text, tap)
                r = r+1

            separator = Gtk.HSeparator()
            box1.pack_start(separator, False, True, 0)
            separator.show()

            box2 = Gtk.VBox()
            box1.pack_start(box2, False, True, 0)

            button = Gtk.Button(stock='gtk-close')
            button.connect("clicked", lambda w: win.hide())
            box2.pack_start(button, True, True, 0)

        self.wins[name].show_all()


    # updates the right side of the offset dialog
    def A810_reading_update(self, _labin, _labout, tap):
        self.mk2rte.get_status()
        tmp = self.mk2rte.get_ADDA ()

        level_fac = 0.305185095 # mV/Bit
        Vin  = level_fac * tmp[0][tap]
        Vout = level_fac * tmp[1][tap]

        _labin("%+06.3f mV" %Vin)
        _labout("%+06.3f mV" %Vout)

        return 1


    ##### fire up default background updates then run main gtk loop
    def main(self):
        #GLib.timeout_add (timeout_DSP_status_reading, self.mk2rte.get_status)    
        #GLib.timeout_add (timeout_DSP_signal_lookup_reading, self.mk2rte.read_signal_lookup, 1)

        Gtk.main()


########################################

print (__name__)
if __name__ == "__main__":
    print (sys.argv, len(sys.argv))
    if len(sys.argv) > 1:
        mk2 = Mk2_Configurator ()
        mk2.main ()
    else:
        mk2 = Mk2_Configurator (True)

## END
