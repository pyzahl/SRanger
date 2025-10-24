#!/usr/bin/env python

## * Python User Control for
## * A Dolby (Digital) Pro-Logic (Thx) emulation and demonstration
## * for the Signal Ranger SP2 DSP board
## * Additional Sound Field processing options and more...
## * 
## * Copyright (C) 2003 Percy Zahl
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


version = "1.0.3"

import pygtk
pygtk.require('2.0')

import gobject, gtk
import os               # use os because python IO is bugy
import time

#import GtkExtra
import struct
import array
from gtk import TRUE, FALSE

wins = {}

def delete_event(win, event=None):
	win.hide()
	# don't destroy window -- just leave it hidden
	return TRUE

# open SRanger, read magic struct
def open_sranger():
	sr = open ("/dev/sranger0", "rw")
	sr.seek (0x4000, 1)
	magic_fmt = ">HHHHHHHHHHHHHHHHHHHHH"
	magic = struct.unpack (magic_fmt, sr.read (struct.calcsize (magic_fmt)))
	sr.close ()
	return magic

# create fir edit windows, FIR param addresses are at magic[14...17]
def create_fir_edit_rf(_button):
	create_fir_edit(_button, magic[10], "FIR Surround Delay")

def create_fir_edit_lf(_button):
	create_fir_edit(_button, magic[11], "Surround Expander")

def create_fir_edit_rr(_button):
	create_fir_edit(_button, magic[12], "FIR Center")

def create_fir_edit_ls(_button):
	create_fir_edit(_button, magic[14], "FIR Left Surround+")

def create_fir_edit_rs(_button):
	create_fir_edit(_button, magic[15], "FIR Right Surround+")

def create_dyn_edit_lr(_button):
	create_dyn_edit(_button, magic[13], "Dynamic Compensation")

def create_gain_edit_out(_button):
	create_gain_edit(_button, magic[8]+1+3*8, "AIC In/Out Gain")

def delay_inv(x):
	return 2048-x

# update one FIR param at given address
def fir_param_update(_adj):
	param_address = _adj.get_data("fir_param_address")
	param = delay_inv(_adj.get_data("fir_param_multiplier")*_adj.value)
#	print ("Address:", param_address)
#	print ("Value:", _adj.value)
#	print ("Data:", param)
	sr = open ("/dev/sranger0", "wb")
	sr.seek (param_address, 1)
	sr.write (struct.pack (">h", param))
	sr.close ()

# update one FIR param at given address
def int_param_update(_adj):
	param_address = _adj.get_data("int_param_address")
	param = int (_adj.get_data("int_param_multiplier")*_adj.value)
#	print ("Address:", param_address)
#	print ("Value:", _adj.value)
#	print ("Data:", param)
	sr = open ("/dev/sranger0", "wb")
	sr.seek (param_address, 1)
	sr.write (struct.pack (">h", param))
	sr.close ()

# create FIR editor for FIR at fir_address and with name
def create_fir_edit(_button, fir_address, name):
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
		                  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=gtk.TRUE,
				  allow_shrink=gtk.TRUE,
				  border_width=10)
		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = gtk.VBox()
		win.add(box1)
		box1.show()

		box2 = gtk.VBox(spacing=0)
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		# get current FIR parameters: FIR.delay and FIR.gain
		sr = open ("/dev/sranger0", "rw")
		sr.seek (fir_address, 1)
		fmt = ">hhhhhhh"
		delay = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		gain  = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		sr.close ()

		delay = map (delay_inv, delay)

		print ("FIRadr:", fir_address)
		print ("Delay:", delay)
		print ("Gain:", gain)
		
		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()

		lab = gtk.Label("Tap Delay [ms]")
		hbox.pack_start(lab)
		lab.show()
		lab = gtk.Label("Tap Gain")
		hbox.pack_start(lab)
		lab.show()

		delay_max = 2048/22.000 # ms (0...2047) / 22.000kHz
		delay_fac = 22.000
		gain_max  = 1.02 # 0...32767 / Q15
		gain_fac  = 32767.0

		# create scales for delay and gain for all taps...
		for tap in range(0,7):
			hbox = gtk.HBox()
			box2.pack_start(hbox)
			hbox.show()

			adjustment = gtk.Adjustment(delay[tap]/delay_fac, 0, delay_max, 0.1, 1, 1)
			scale = gtk.HScale(adjustment)
			scale.set_usize(150, 30)
			scale.set_update_policy(gtk.UPDATE_DELAYED)
			scale.set_digits(1)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment.set_data("fir_param_address", fir_address+tap) 
			adjustment.set_data("fir_param_multiplier", delay_fac) 
			adjustment.connect("value-changed", fir_param_update)
			
			adjustment = gtk.Adjustment(gain[tap]/gain_fac, 0, gain_max, 0.001, 0.02, 0.02)
			scale = gtk.HScale(adjustment)
			scale.set_usize(150, 30)
			scale.set_update_policy(gtk.UPDATE_DELAYED)
			scale.set_digits(3)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment.set_data("fir_param_address", fir_address+tap+7) 
			adjustment.set_data("fir_param_multiplier", gain_fac) 
			adjustment.connect("value-changed", fir_param_update)

		separator = gtk.HSeparator()
		box1.pack_start(separator, expand=FALSE)
		separator.show()

		box2 = gtk.VBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = gtk.Button("close")
		button.connect("clicked", lambda w: win.hide())
		box2.pack_start(button)
		button.set_flags(gtk.CAN_DEFAULT)
		button.grab_default()
		button.show()
	wins[name].show()
	
# create FIR editor for FIR at fir_address and with name
def create_dyn_edit(_button, int_address, name):
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
		                  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=gtk.TRUE,
				  allow_shrink=gtk.TRUE,
				  border_width=10)
		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = gtk.VBox()
		win.add(box1)
		box1.show()

		labwidth = 150

		box2 = gtk.VBox(spacing=0)
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		# get current FIR parameters: FIR.delay and FIR.gain
		sr = open ("/dev/sranger0", "rw")
		sr.seek (int_address, 1)
		fmt = ">hhhhhhh"
		delay = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		gain  = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		sr.close ()

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("Surround Max")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(delay[0], 1024, 8192, 1, 64, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+0) 
		adjustment.set_data("int_param_multiplier", 1) 
		adjustment.connect("value-changed", int_param_update)

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("S Detect Limit")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(-gain[0], 10, 5000, 1, 16, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+7+0) 
		adjustment.set_data("int_param_multiplier", -1) 
		adjustment.connect("value-changed", int_param_update)
		

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("Surround Base")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(delay[1], 0, 4096, 1, 16, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+1) 
		adjustment.set_data("int_param_multiplier", 1) 
		adjustment.connect("value-changed", int_param_update)

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("Center Base")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(gain[1], 1024, 9216, 1, 16, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+7+1) 
		adjustment.set_data("int_param_multiplier", 1) 
		adjustment.connect("value-changed", int_param_update)

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("Surround Speed")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(delay[2], 1, 64, 1, 4, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+2) 
		adjustment.set_data("int_param_multiplier", 1) 
		adjustment.connect("value-changed", int_param_update)

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()
		lab = gtk.Label("S Dyn.Expand Gain")
		lab.set_usize(labwidth, -1)
		hbox.pack_start(lab)
		lab.show()
		adjustment = gtk.Adjustment(gain[2], 8192, 32767, 1, 16, 1)
		scale = gtk.HScale(adjustment)
		scale.set_usize(150, 30)
		scale.set_update_policy(gtk.UPDATE_DELAYED)
		scale.set_digits(1)
		scale.set_draw_value(TRUE)
		hbox.pack_start(scale)
		scale.show()
		adjustment.set_data("int_param_address", int_address+2) 
		adjustment.set_data("int_param_multiplier", 1) 
		adjustment.connect("value-changed", int_param_update)

		separator = gtk.HSeparator()
		box1.pack_start(separator, expand=FALSE)
		separator.show()

		box2 = gtk.VBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = gtk.Button("close")
		button.connect("clicked", lambda w: win.hide())
		box2.pack_start(button)
		button.set_flags(gtk.CAN_DEFAULT)
		button.grab_default()
		button.show()
	wins[name].show()
	
# update one FIR param at given address
def aic_dbgain_update(_adj):
	gainreg = { -42: 15,
				-36: 1, -30: 2, -24: 3, -18: 4,
				-12: 5,  -9: 6,  -6: 7,  -3: 8,
				0: 0,
				3: 9,   6: 10,  9: 11,  12: 12,
				18: 13, 24: 14,
				}
	param_address = _adj.get_data("aic_dbgain_address")
#	print ("Address:", param_address)
#	print ("Value:", _adj.value)
	sr = open ("/dev/sranger0", "wb")
	sr.seek (param_address, 1)
	db_in  = int(_adj.get_data("aic_dbgain_in_adj").value)
	db_out = int(_adj.get_data("aic_dbgain_out_adj").value)
#	print ("dB in:  ", db_in)
#	print ("dB out: ", db_out)

	# adjust
	if (db_in < -12 or db_in > 12):
		db_in = db_in/6*6
	else:
		db_in = db_in/3*3

	if (db_out < -12 or db_out > 12):
		db_out = db_out/6*6
	else:
		db_out = db_out/3*3

##	_adj.get_data("aic_dbgain_in_adj").set_value (db_in);
##	_adj.get_data("aic_dbgain_out_adj").set_value (db_out);
#	print ("dB in:  ", db_in, gainreg[db_in]<<4)
#	print ("dB out: ", db_out, gainreg[db_out])
#	print ("Reg: ", gainreg[db_in]<<4 | gainreg[db_out])

	sr.write (struct.pack (">h", gainreg[db_in]<<4 | gainreg[db_out]))
	sr.close ()

	# set mode MD_AIC_RECONFIG (==8) in statemachine
	sr = open ("/dev/sranger0", "wb")
	sr.seek (magic[5], 1)
	sr.write (struct.pack (">h", 8))
	sr.close ()


# create Gain edjustments
def create_gain_edit(_button, dbgain_address, name):
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
		                  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=gtk.TRUE,
				  allow_shrink=gtk.TRUE,
				  border_width=10)

		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = gtk.VBox()
		win.add(box1)
		box1.show()

		box2 = gtk.VBox(spacing=0)
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		# get current Gain parameters
		#		sr = open ("/dev/sranger0", "rw")
		#		sr.seek (dbgain_address, 1)
		#		fmt = ">hhhhhhhh"
		#		dbgain  = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		#		sr.close ()

		hbox = gtk.HBox()
		box2.pack_start(hbox)
		hbox.show()

		lab = gtk.Label("In Gain [dB]")
		hbox.pack_start(lab)
		lab.show()

		lab = gtk.Label("Out Gain [dB]")
		hbox.pack_start(lab)
		lab.show()

		aic_in_name  = ["L", "R", "-", "-",  "-", "-", "-", "-"  ]
		aic_in_gain  = [ 3,   3,   0,   0,    0,   0,   0,   0   ]
		aic_out_name = ["L", "R", "SL+", "SR+",  "S", "SLR+", "C", "Sub" ]
		aic_out_gain = [-12, -12, -12,  -12,   -12,   -12, -30,  -12  ]

		# create scales for delay and gain for all taps...
		for aic in range(0,8):
			hbox = gtk.HBox()
			box2.pack_start(hbox)
			hbox.show()
			
			lab = gtk.Label("AIC"+str(aic)+": "+aic_in_name[aic])
			lab.set_usize(70, -1)
			hbox.pack_start(lab)
			lab.show()

			adjustment1 = gtk.Adjustment(aic_in_gain[aic], -40, 24, 1, 3, 0)
			scale = gtk.HScale(adjustment1)
			scale.set_usize(150, 30)
			scale.set_update_policy(gtk.UPDATE_DELAYED)
			scale.set_digits(0)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment1.set_data("aic_dbgain_address", dbgain_address+aic) 
			adjustment1.connect("value-changed", aic_dbgain_update)

			adjustment2 = gtk.Adjustment(aic_out_gain[aic], -40, 24, 1, 3, 0)
			scale = gtk.HScale(adjustment2)
			scale.set_usize(150, 30)
			scale.set_update_policy(gtk.UPDATE_DELAYED)
			scale.set_digits(0)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment2.set_data("aic_dbgain_address", dbgain_address+aic) 
			adjustment2.connect("value-changed", aic_dbgain_update)

			adjustment1.set_data("aic_dbgain_in_adj", adjustment1) 
			adjustment1.set_data("aic_dbgain_out_adj", adjustment2) 
			adjustment2.set_data("aic_dbgain_in_adj", adjustment1) 
			adjustment2.set_data("aic_dbgain_out_adj", adjustment2) 

			lab = gtk.Label(aic_out_name[aic])
			lab.set_usize(70, -1)
			hbox.pack_start(lab)
			lab.show()


		separator = gtk.HSeparator()
		box1.pack_start(separator, expand=FALSE)
		separator.show()

		box2 = gtk.VBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = gtk.Button("close")
		button.connect("clicked", lambda w: win.hide())
		box2.pack_start(button)
		button.set_flags(gtk.CAN_DEFAULT)
		button.grab_default()
		button.show()
	wins[name].show()

def create_meter(_button, data_address, name):
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
		                  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=gtk.TRUE,
				  allow_shrink=gtk.TRUE,
				  border_width=10)
				  
		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = gtk.VBox()
		win.add(box1)
		box1.show()

		box2 = gtk.VBox(spacing=0)
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		vu_gn = gtk.Label("---- ---- ---- ----")
		vu_gn.set_padding(10, 10)
		box2.pack_start(vu_gn)
		vu_gn.show()
		
		func = [None, 0]
		def update_meter(label=vu_gn, data_address=data_address, count=[0]):
			# get current Gain parameters
			sr = open ("/dev/sranger0", "rw")
			sr.seek (data_address, 1)
			fmt = ">hhhh"
			data = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
			sr.close ()
			count[0] = count[0] + 1
			label.set_text(str(data))
			return TRUE

		func = [update_meter, 0]
		def start_meter(_button, func=func):
			if not func[1]:
				func[1] = timeout_add(100, func[0])

		def stop_meter(_button, func=func):
			if func[1]:
				timeout_remove(func[1])
				func[1] = 0


		box2 = gtk.VBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = gtk.Button("close")
		button.connect("clicked", lambda w: win.hide())
		box2.pack_start(button)
		button.set_flags(gtk.CAN_DEFAULT)
		button.grab_default()
		button.show()
		
		button = gtk.Button("start")
		button.connect("clicked", start_meter)
		box2.pack_start(button)
		button.show()
		
		button = gtk.Button("stop")
		button.connect("clicked", stop_meter)
		box2.pack_start(button)
		button.show()
		
		box1 = gtk.VBox()
		win.add(box1)
		box1.show()
	wins[name].show()


def do_exit(button):
	gtk.main_quit()

def create_main_window():
	buttons = {
		"AIC4/5 Surround FIR": create_fir_edit_rf,
		"AIC4 Left Surround+ FIR": create_fir_edit_ls,
		"AIC5 Right Surround+ FIR": create_fir_edit_rs,
#		"AIC4/5 Surround Dyn Expand": create_fir_edit_lf,
#		"AIC6 Center FIR": create_fir_edit_rr,
		"AIC4/5/6 Dyn Comp": create_dyn_edit_lr,
		"AIC Gains": create_gain_edit_out,
#		"VU Meter": create_vu_meter,
   	}
        win = gobject.new(gtk.Window,
	              type=gtk.WINDOW_TOPLEVEL,
		      title='Thx Control',
		      allow_grow=gtk.TRUE,
		      allow_shrink=gtk.TRUE,
		      border_width=5)
		      
        win.set_name("main window")
	win.set_usize(240, 300)
	win.set_uposition(20, 20)
	win.connect("destroy", do_exit)
	win.connect("delete_event", do_exit)
	win.set_title("Dolby Thx Control")
	box1 = gtk.VBox(FALSE, 0)
	win.add(box1)
	box1.show()
	scrolled_window = gtk.ScrolledWindow()
	scrolled_window.set_border_width(10)
	scrolled_window.set_policy(gtk.POLICY_AUTOMATIC, gtk.POLICY_AUTOMATIC)
	box1.pack_start(scrolled_window)
	scrolled_window.show()
	box2 = gtk.VBox()
	box2.set_border_width(10)
	scrolled_window.add_with_viewport(box2)
	box2.show()
	k = buttons.keys()
	k.sort()
	for i in k:
		button = gtk.Button(i)
		if buttons[i]:
			button.connect("clicked", buttons[i])
		else:
			button.set_sensitive(FALSE)
		box2.pack_start(button)
		button.show()

	separator = gtk.HSeparator()
	box1.pack_start(separator, expand=FALSE)
	separator.show()
	box2 = gtk.VBox(spacing=10)
	box2.set_border_width(10)
	box1.pack_start(box2, expand=FALSE)
	box2.show()
	button = gtk.Button("close")
	button.connect("clicked", do_exit)
	button.set_flags(gtk.CAN_DEFAULT)
	box2.pack_start(button)
	button.grab_default()
	button.show()
	win.show()
	

# main():

magic = open_sranger()
print ("Magic:", magic)
create_main_window()
gtk.mainloop()
print ("Byby.")

