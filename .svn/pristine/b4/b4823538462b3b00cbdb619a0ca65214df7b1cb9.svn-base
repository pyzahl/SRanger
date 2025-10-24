#!/usr/bin/env python

## * Python User Control for
## * Configuration and SPM Approach Control tool for the FB_spm DSP program/GXSM2
## * for the Signal Ranger STD/SP2 DSP board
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

version = "2.1.0"

import pygtk
pygtk.require('2.0')

import gobject, gtk
import os		# use os because python IO is bugy
import time
import math

import pango
import gtk.gdk as gdk

#import GtkExtra
import struct
#import array
from Numeric import *


# Set here the SRanger dev to be used:
sr_dev_path = "/dev/sranger0"

### ROUTE & KML SETUP ###
# reading coordinates from kml, GPS route, ... start tag:
# <coordinates>lat,lon,ele lat,lon, ele ...</coordinate>
route = 'RP2IPBP'
#route = 'D2R2'

# rider setup and updates
load_rider    = '/home/pzahl/Desktop/load_rider.kml'
update_target = 'http://localhost/~pzahl/setup_rider.kml'
update_target_file = '/home/pzahl/public_html/setup_rider.kml'
setup_link    = 'http://localhost/~pzahl/update_rider_networklink_control.kml'
setup_link_file = '/home/pzahl/public_html/update_rider_networklink_control.kml'
update_link   = 'http://localhost/~pzahl/update_rider.kml'
update_link_file = '/home/pzahl/public_html/update_rider.kml'

kml_extensions = 'xmlns="http://www.opengis.net/kml/2.2" xmlns:gx="http://www.google.com/kml/ext/2.2" xmlns:kml="http://www.opengis.net/kml/2.2" xmlns:atom="http://www.w3.org/2005/Atom"'
#kml_extensions = 'xmlns="http://www.opengis.net/kml/2.2" xmlns:gx="http://www.google.com/kml/ext/2.2"'

#########################################


global SPM_STATEMACHINE  # at magic[5]
global CR_COUNTER        # at magic[21]
global SPM_FEEDBACK      # at magic[9]
global analog_offset	 # at magic[10]+16
global analog_out_offset # at magic[10]+8+2*2*8+8+6*32+2*128
global AIC_gain          # at magic[8]+1+3*8
global AIC_in_buffer	 # at magic[6]
global EXT_CONTROL       # at magic[20]
global SPM_SCAN          # at magic[11]
global offset_mutex
global forceupdate	 # force update routine: bit 0-8 are for the offset adjustment

global AIC_slow

global gatetime_ms

global grade
global rider_draft
global mg_rider
global mrider

global distance
global distance_wheel
global elevation
global climb
global map_elevation

global speed_dt_hist
global speed_av
global power_av
global speed_rel_av

global speed_max
global power_max

global time_last_reading
global moving_time
global readings

global rounds
global rounds_flg

global rider_last
global rider_update_distance

global rider_view_range
global rider_view_tilt
global rider_view_height

global n_smooth
global hskl
global osd_text
global refresh
refresh=0

updaterate = 80	# update time watching the SRanger in ms
rider_update_distance = 10

wins = {}

global osd_win

BORDER_WIDTH=1

def osd(text, bgcolor, fgcolor, fontdesc,
        use_markup=False, alignment=pango.ALIGN_LEFT,
        fake_translucent_bg=False, drop_shadow=False,
        max_width=None, debug_frame=False, ellipsize=pango.ELLIPSIZE_NONE):
    assert isinstance(fontdesc, pango.FontDescription)
    win = gtk.Window(gtk.WINDOW_POPUP)
    win.add_events(gtk.gdk.ENTER_NOTIFY_MASK)
    darea = gtk.DrawingArea()
    win.add(darea)
    darea.show()
    if use_markup:
        layout = win.create_pango_layout('')
        layout.set_markup(text)
    else:
        layout = win.create_pango_layout(text)
    try:
        layout.set_ellipsize(ellipsize)
    except AttributeError:
        print "ellipsize attribute not supported, ignored"
    layout.set_justify(False)
    layout.set_alignment(alignment)
    layout.set_font_description(fontdesc)
    if max_width is None:
        MAX_WIDTH = gdk.screen_width() - 8
    else:
        MAX_WIDTH = max_width - 8
    layout.set_width(pango.SCALE*MAX_WIDTH)
    if ellipsize != pango.ELLIPSIZE_NONE:
        layout.set_wrap(pango.WRAP_WORD)
    width, height = layout.get_pixel_size()
    off_x = BORDER_WIDTH*2
    off_y = BORDER_WIDTH*2

    if alignment == pango.ALIGN_CENTER:
        off_x -= MAX_WIDTH/2 - width/2
    elif alignment == pango.ALIGN_RIGHT:
        off_x -= MAX_WIDTH - width
    
    width += BORDER_WIDTH*4
    height += BORDER_WIDTH*4
    if drop_shadow:
        drop_shadow_distance = max(2, int(fontdesc.get_size()/pango.SCALE*0.1))
        width += drop_shadow_distance
        height += drop_shadow_distance
    darea.set_size_request(width, height)
    darea.realize()
    pixmap = gtk.gdk.Pixmap(darea.window, width, height)
    #pixmap.set_colormap(darea.window.get_colormap())
    
    fg_gc = gdk.GC(pixmap); fg_gc.copy(darea.style.fg_gc[gtk.STATE_NORMAL])
    bg_gc = gdk.GC(pixmap); bg_gc.copy(darea.style.fg_gc[gtk.STATE_NORMAL])
    fg_gc.set_foreground(darea.get_colormap().alloc_color(fgcolor))
    bg_gc.set_background(darea.get_colormap().alloc_color(bgcolor))
    pixmap.draw_rectangle(bg_gc, True, 0, 0, width, height)
    pixmap.draw_layout(fg_gc, off_x, off_y, layout)

    if debug_frame:
        pixmap.draw_rectangle(fg_gc, False, 0, 0, width - 1, height - 1)

    bitmap = gtk.gdk.Pixmap(darea.window, width, height, 1)
    #bitmap.set_colormap(darea.window.get_colormap())
    
    fg_gc = gdk.GC(bitmap)
    bg_gc = gdk.GC(bitmap)
    fg_gc.set_foreground(gdk.Color(pixel=-1))
    bg_gc.set_background(gdk.Color(pixel=0))

    if fake_translucent_bg:
        w, h = 2, 2
        stipple = gtk.gdk.Pixmap(None, w, h, 1)
        stipple.draw_rectangle(bg_gc, True, 0, 0, w, h)
        stipple.draw_point(fg_gc, 0, 0)
        stipple.draw_point(fg_gc, 1, 1)
        fg_gc.set_stipple(stipple)
        bitmap.draw_rectangle(bg_gc, True, 0, 0, width, height)
        fg_gc.set_fill(gtk.gdk.STIPPLED)
        bitmap.draw_rectangle(fg_gc, True, 0, 0, width, height)
        fg_gc.set_fill(gtk.gdk.SOLID)

        # draw corners
        
        corner_size = int(fontdesc.get_size()/pango.SCALE*0.5)
        fg_gc.set_function(gtk.gdk.AND)
        gc = gdk.GC(bitmap)
        corner = gtk.gdk.Pixmap(bitmap, corner_size, corner_size)
        def draw_corner(angle1, x, y, arc_x0, arc_y0):
            gc.set_foreground(gdk.Color(pixel=0))
            corner.draw_rectangle(gc, True, 0, 0, corner_size, corner_size)
            gc.set_foreground(gdk.Color(pixel=1))
            corner.draw_arc(gc, True, arc_x0, arc_y0, corner_size*2, corner_size*2,
                            angle1*64, 90*64)
            bitmap.draw_drawable(fg_gc, corner, 0, 0, x, y, corner_size, corner_size)
        # top-left
        draw_corner(90, 0, 0, 0, 0)
        # bottom-left
        draw_corner(180, 0, height - corner_size, 0, -corner_size)
        # bottom-right
        draw_corner(270, width - corner_size, height - corner_size, -corner_size, -corner_size)
        # top-right
        draw_corner(0, width - corner_size, 0, -corner_size, 0)
        
        fg_gc.set_function(gtk.gdk.SET)
    else:
        bitmap.draw_rectangle(bg_gc, True, 0, 0, width, height)
    bitmap.draw_layout(fg_gc, off_x, off_y, layout)
    bitmap.draw_layout(fg_gc, off_x + BORDER_WIDTH, off_y, layout)
    bitmap.draw_layout(fg_gc, off_x + BORDER_WIDTH, off_y + BORDER_WIDTH, layout)
    bitmap.draw_layout(fg_gc, off_x, off_y + BORDER_WIDTH, layout)
    bitmap.draw_layout(fg_gc, off_x - BORDER_WIDTH, off_y + BORDER_WIDTH, layout)
    bitmap.draw_layout(fg_gc, off_x - BORDER_WIDTH, off_y, layout)
    bitmap.draw_layout(fg_gc, off_x - BORDER_WIDTH, off_y - BORDER_WIDTH, layout)
    bitmap.draw_layout(fg_gc, off_x, off_y - BORDER_WIDTH, layout)
    bitmap.draw_layout(fg_gc, off_x + BORDER_WIDTH, off_y - BORDER_WIDTH, layout)

    if drop_shadow:
        bitmap.draw_layout(fg_gc, off_x + drop_shadow_distance,
                           off_y + drop_shadow_distance, layout)
    if debug_frame:
        bitmap.draw_rectangle(fg_gc, False, 0, 0, width - 1, height - 1)

    darea.window.set_back_pixmap(pixmap, False)
    win.window.shape_combine_mask(bitmap, 0, 0)
    win.width = width
    win.height = height
    return win

def popup(text, bgcolor=None, fgcolor=None, fontdesc=None, use_markup=False):
    assert isinstance(fontdesc, pango.FontDescription)
    win = gtk.Window(gtk.WINDOW_POPUP)
    win.set_border_width(0)
    frame = gobject.new(gtk.Frame, shadow_type=gtk.SHADOW_ETCHED_OUT,
                        visible=True)
    win.add(frame)
    label = gobject.new(gtk.Label, use_markup=True, label=text, visible=True)
    label.modify_font(fontdesc)
    
    frame.add(label)

    win.show()
    win.width, win.height = win.allocation.width, win.allocation.height
    return win

def delete_event(win, event=None):
	win.hide()
	# don't destroy window -- just leave it hidden
	return True


# open SRanger, read magic offsets (look at FB_spm_dataexchange.h -> SPM_MAGIC_DATA_LOCATIONS)
def open_sranger():
	sr = open (sr_dev_path, "rw")
	sr.seek (0x4000, 1)
	magic_fmt = ">HHHHHHHHHHHHHHHHHHHHHH"
	magic = struct.unpack (magic_fmt, sr.read (struct.calcsize (magic_fmt)))
	sr.close ()
	return magic

def toggle_flag(w, mask):
	sr = open (sr_dev_path, "wb")
	if w.get_active():
		sr.seek (magic[5], 1)
	else:
		sr.seek (magic[5]+1, 1)
	sr.write (struct.pack (">h", mask))
	sr.close ()
	get_status()

def ride_control(_object, _value, _identifier):
	global grade
	global rider_draft
	global mg_rider
	global mrider
	global rider_update_distance
	global distance

	global rider_view_range
	global rider_view_tilt
	global rider_view_height

	if _identifier=="grade":
		grade = _object.get_value()

	if _identifier=="rider_draft":
		rider_draft = _object.get_value()

	if _identifier=="mrider":
		mrider = _object.get_value()
		mg_rider  = mrider*9.81 # 80kg rider+bike

	if _identifier=="rider_update":
		rider_update_distance = _object.get_value()

	if _identifier=="put_rider":
		distance = _object.get_value()

	if _identifier=="rider_view_range":
		rider_view_range = _object.get_value()
	if _identifier=="rider_view_tilt":
		rider_view_tilt = _object.get_value()
	if _identifier=="rider_view_height":
		rider_view_height = _object.get_value()

	return 1

# create SR DSP SPM settings dialog
def create_ride_settings_edit(_button):
	global grade
	global rider_draft
	global mrider
	global rider_update_distance
	global rider_view_range
	global rider_view_tilt
	global rider_view_height
	name = "DSP Bike VR/Computer Settings"
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
				  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=False,
				  allow_shrink=False,
				  border_width=10)
		wins[name] = win
		win.connect("delete_event", delete_event)
		

		box1 = gobject.new(gtk.VBox(spacing=5))
		win.add(box1)
		box1.show()

		box2 = gobject.new(gtk.VBox(spacing=5))
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()
		# Grade
		adj = gtk.Adjustment(grade, -35.0, 35.0, .1, 1, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "grade")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Grade ")
		label1.show()

		label2 = gobject.new(gtk.Label, label=" %, Mass rider+bike ")
		label2.show()

		adj = gtk.Adjustment(mrider, 40, 120, 1, 10, 0)
		spinner2 = gtk.SpinButton(adj, 0, 0)
		spinner2.set_digits(1)
		spinner2.set_snap_to_ticks(True)
		spinner2.set_wrap(False)
		spinner2.set_numeric(True)
		spinner2.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner2.connect('value-changed', ride_control, 0, "mrider")
		spinner2.show()

		label3 = gobject.new(gtk.Label, label=" kg  ")
		label3.show()

		box3 = gobject.new(gtk.HBox())
		hbox.pack_start(box3)
		box3.show()		
		box3.pack_start(label1)
		box3.pack_start(spinner)
		box3.pack_start(label2)
		box3.pack_start(spinner2)
		box3.pack_start(label3)

		# Rider Draft
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()
		
		adj = gtk.Adjustment(rider_draft, 0.0, 40.0, 1, 5, 10)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "rider_draft")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Rider Draft ")
		label1.show()

		label2 = gobject.new(gtk.Label, label="%   ")
		label2.show()

		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()
		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)

		# Rider Update Distance
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()
		
		adj = gtk.Adjustment(rider_update_distance, 1.0, 100.0, 0.1, 2, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "rider_update")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Rider Update ")
		label1.show()

		label2 = gobject.new(gtk.Label, label="m   ")
		label2.show()

		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()
		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)

		# Put Rider at
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()

 		adj = gtk.Adjustment(distance, 0.0, 10000.0, 0.1, 1, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "put_rider")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Put Rider at ")
		label1.show()

		label2 = gobject.new(gtk.Label, label="km  ")
		label2.show()

		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)

		# Rider view range
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()

 		adj = gtk.Adjustment(rider_view_range, 0.0, 10000.0, 1, 5, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "rider_view_range")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Rider View Range")
		label1.show()

		label2 = gobject.new(gtk.Label, label="m   ")
		label2.show()

		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)

		# Rider view tilt
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()

 		adj = gtk.Adjustment(rider_view_tilt, 0.0, 90.0, 1, 5, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "rider_view_tilt")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Rider View Tilt")
		label1.show()

		label2 = gobject.new(gtk.Label, label="deg ")
		label2.show()

		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)

		# Rider view height
		hbox = gobject.new(gtk.HBox())
		box2.pack_start(hbox)
		hbox.show()

 		adj = gtk.Adjustment(rider_view_height, 0.0, 1000.0, 1, 10, 0)
		spinner = gtk.SpinButton(adj, 0, 0)
		spinner.set_digits(1)
		spinner.set_snap_to_ticks(True)
		spinner.set_wrap(False)
		spinner.set_numeric(True)
		spinner.set_update_policy(gtk.UPDATE_IF_VALID)
		spinner.connect('value-changed', ride_control, 0, "rider_view_height")
		spinner.show()

		label1 = gobject.new(gtk.Label, label="Rider View Height")
		label1.show()

		label2 = gobject.new(gtk.Label, label="m    ")
		label2.show()

		hbox.pack_start(label1)
		hbox.pack_start(spinner)
		hbox.pack_start(label2)


	wins[name].show()

def computer_reset(_button):
	global readings
	global moving_time
	global time_last_reading
	global distance
	global distance_wheel
	global climb
	global elevation
	global speed_av
	global speed_max
	global speed_rel_av
	global power_av
	global power_max
	time = CR_COUNTER[8]/22400. # sec
	time_last_reading = time
	moving_time = 0.
	readings = 1.
	distance = 0.
	distance_wheel = 0.
	elevation = 0.
	climb = 0.
	speed_av = 0.
	speed_max = 0.
	power_av = 0.
	power_max = 0.
	speed_rel_av = 0.


# create info dialog
def create_info(_button):
	address = magic[0]
	name = "General SRanger DSP code info"
	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
				  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=True,
				  allow_shrink=True,
				  border_width=10)
		wins[name] = win
		win.set_size_request(300, 220)
		win.connect("delete_event", delete_event)

		box1 = gobject.new(gtk.VBox())
		win.add(box1)
		box1.show()

		box2 = gobject.new(gtk.VBox(spacing=0))
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		lab = gobject.new(gtk.Label, label="Magic ID: %04X" %magic[0])
		box2.pack_start(lab)
		lab.show()

		lab = gobject.new(gtk.Label, label="SPM Version: %04X" %magic[1])
		box2.pack_start(lab)
		lab.show()

		lab = gobject.new(gtk.Label, label="Software ID: %04X" %magic[4])
		box2.pack_start(lab)
		lab.show()

		lab = gobject.new(gtk.Label, label="DSP Code Released: " + "%02X." %(magic[3] & 0xFF) + "%02X." %((magic[3] >> 8) & 0xFF) +"%X " %magic[2])
		box2.pack_start(lab)
		lab.show()

		separator = gobject.new(gtk.HSeparator())
		box1.pack_start(separator, expand=False)
		separator.show()

		separator = gobject.new(gtk.HSeparator())
		box1.pack_start(separator, expand=False)
		separator.show()

		box2 = gobject.new(gtk.VBox(spacing=10))
		box2.set_border_width(10)
		box1.pack_start(box2, expand=False)
		box2.show()
		
		button = gtk.Button(stock='gtk-close')
		button.connect("clicked", lambda w: win.hide())
		box2.pack_start(button)
		button.set_flags(gtk.CAN_DEFAULT)
		button.grab_default()
		button.show()
	wins[name].show()

def get_status():
	global offset_mutex
	global SPM_STATEMACHINE
	global SPM_FEEDBACK
        global CR_COUNTER
 	global AIC_in_buffer
	global analog_offset
	global analog_out_offset

	sr = open (sr_dev_path)

	if offset_mutex == 0:
		fmt = ">hhhhhhhhllllllll"
		os.lseek (sr.fileno(), magic[10] + 16, 0)
		analog_offset = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))
		fmt = ">hhhhhhhh"
		os.lseek (sr.fileno(), magic[10] + 16 + 8+2*2*8+8+6*32+2*128, 0)
		analog_out_offset = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))
	
	
	fmt = ">hhhhlllhhhhhh"
	os.lseek (sr.fileno(), magic[5], 0)
	SPM_STATEMACHINE = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))

        fmt = ">hhhhHHHHLLLLLh"
        os.lseek (sr.fileno(), magic[21], 0)
        CR_COUNTER = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))
 
	fmt = ">hhhhhhhhhhhhhhhh"
	os.lseek (sr.fileno(), magic[6], 0)
	AIC_in_buffer = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))

	fmt = ">hhhhhhlh"
	os.lseek (sr.fileno(), magic[9], 0)
	SPM_FEEDBACK = struct.unpack (fmt, os.read (sr.fileno(), struct.calcsize (fmt)))

	sr.close ()
	return 1

#################################

def check_dsp_speedometer():
	global osd_text
	global osd_win
	global refresh
	
	global readings
	global time_last_reading
	global rounds
	global rounds_flg
	global moving_time
	global distance
	global distance_wheel
	global elevation
	global climb
	global speed_dt_hist
	global speed_av
	global speed_max
	global speed_rel_av
	global power_av	
	global power_max

	global grade
	global mg_rider
	global mrider

	time = CR_COUNTER[8]/22000. # sec
	dt = time - time_last_reading
	time_last_reading = time

	v = 2.124/(CR_COUNTER[9]/22000.)  # m/s
	if (CR_COUNTER[9] <= 1500):
		v = 0.
		
	if (rounds == CR_COUNTER[10]):
		if (time-rounds_flg > 3):
			v = 0.
	else:
		rounds_flg=time

	rounds = CR_COUNTER[10]

	km2mph = 0.62137119
	mps2mph = km2mph*3.6

	speed = v*3.6        # km/h
	mph = speed*km2mph   # mph
	power = 0.

	# speed -> power calibration from cycleops fluid 2
	c0=13.244   # offset in Watts
	c1=2.0982*mps2mph   # linear term x mph  (converted to m/s coef.)
	c2=0.53274*mps2mph*mps2mph  # quadratic x mph^2  (converted to m/s coef.)

	speed_real = 0.
	v_real = 0.
	p_climb = 0.

	tp = move_rider(1000.*distance, route, track_points)
	if grade > 34:
		grade_map = tp[4]
	else:
		grade_map = grade
	grade_fac = grade_map/100.

	p_accel = 0.5 * mrider * (speed_dt_hist[2]*speed_dt_hist[2] - speed_dt_hist[1]*speed_dt_hist[1]) * speed_dt_hist[5]
	if abs (p_accel) > 0:
		speed_dt_hist[6] = p_accel

	if speed > 0:
		power = c0 + (c1  + c2*v)*v
		c0 = c0 - 0.5*mrider*speed_dt_hist[1]*speed_dt_hist[1]*speed_dt_hist[5] # accel adjust: 1/2 m v_prev^2 dt
		c1 = c1 + mg_rider*grade_fac     # grade adjustment
		c2 = c2 * (1.-rider_draft/100.)  # draft reduces quadratic term
		c2 = c2 + 0.5*mrider*speed_dt_hist[5] # accel adjust: 1/2 m dt
		ca = 0.5*c1/c2
		arg = ca*ca - (c0-power)/c2
		if (arg > 0):
			root = math.sqrt (arg)
			v_real = -ca + root  # m/s
			if (v_real < 0):
				v_real = 0
		else:
			v_real = 0.
		mph_real = v_real*mps2mph
		speed_real = mph_real/km2mph
		p_climb = mg_rider * grade_fac * v_real
		elevation = elevation + dt*grade_fac*v_real

		if grade_fac > 0:
			climb = climb + dt*grade_fac*v_real
		distance = distance + dt*v_real/1000.

		speed_av = speed_av + speed
		speed_rel_av = speed_rel_av + speed_real
		power_av = power_av + power
		readings = readings + 1.
		moving_time = moving_time + dt
		distance_wheel = distance_wheel + dt*speed/1000.

		if power > power_max:
		       power_max = power

	speed_dt_hist[0] = speed_dt_hist[1]
	speed_dt_hist[1] = speed_dt_hist[2]
	speed_dt_hist[2] = v_real
	speed_dt_hist[3] = speed_dt_hist[4]
	speed_dt_hist[4] = speed_dt_hist[5]
	speed_dt_hist[5] = dt
	
	h = int (moving_time/3600.)
	m = int ((moving_time - h*3600.)/60.)
	s = moving_time - h*3600. - m*60.

	refresh = refresh+1
	if refresh < 2:
		return 1
	refresh = 0

	spantag = "<span size=\"32000\" color=\"#ff0000\">"
	computer_display = (spantag + "<b>"
#	      + "Spd: %.2f km/h"%speed + " (%.2f)"%(speed_av/readings)
#	      + "\nSpeed: %.2f mph"%mph    + " (%.2f)"%(speed_av/readings*0.62137119)
#	      + "\nSpeed: %.3f m/s"%v
#	      + "\nDst: %0.3f km"%distance_wheel
	      + "\n%0.1f km/h"%speed_real + " (%.2f)"%(speed_rel_av/readings)
	      + "\n%0.1f W"%power + " (%.1f)"%(power_av/readings) + " [%.1f]"%(power_max)
	      + "\ngrade %.2f"%grade_map + " %"+"  D%.0f"%rider_draft + " %"
	      + "\n%0.3f km"%distance
	      + "\n%02d"%h + ":%02d"%m + ":%04.1f "%s
#	      + "\nPcl: %0.1f W"%p_climb + " Pacc:%.1f W "%speed_dt_hist[6]
	      + "\nClimb: %0.1f m"%climb
#	      + "\nRel: %0.1f m"%elevation
	      + "\nMap: %0.1f m"%tp[3] + "  H: %.0f"%tp[5]
#	      + "\nround:  %012d" %(CR_COUNTER[9]) + "\nrounds: %012d" %(CR_COUNTER[10]) + "\nDSP time: %012d" %(CR_COUNTER[8])
	      + "</b></span>")
	
	if osd_text <> computer_display:
		osd_text = computer_display

		w = osd_win
		osd_win = osd (computer_display,
			       "#000000", "#80ff80",
			       pango.FontDescription("sans serif 32"),
			       use_markup=True, drop_shadow=False, ellipsize=pango.ELLIPSIZE_END)
		#	osd_win.move(50, 50) # gdk.screen_height() - osd_win.height - 10)
		#	osd_win.move(gdk.screen_width()/2 - osd_win.width/2, gdk.screen_height() - osd_win.height - 10)
		osd_win.move(gdk.screen_width() - 600, 50)
		osd_win.show()
		
		w.destroy ();

	return 1



def do_exit(button):
        gtk.main_quit()

def destroy(*args):
        gtk.main_quit()


def create_main_window():
	buttons = {
		   "CR Computer Reset": computer_reset,
		   "Ride Settings": create_ride_settings_edit,
		   "zSR DSP Info": create_info,
	   	 }
	win = gobject.new(gtk.Window,
	             type=gtk.WINDOW_TOPLEVEL,
                     title='SR DSP Bike Computer '+version,
                     allow_grow=True,
                     allow_shrink=True,
                     border_width=5)
	win.set_name("main window")
	win.set_size_request(220, 380)
	win.connect("destroy", destroy)
	win.connect("delete_event", destroy)

	box1 = gobject.new(gtk.VBox(False, 0))
	win.add(box1)
	box1.show()
	scrolled_window = gobject.new(gtk.ScrolledWindow())
	scrolled_window.set_border_width(10)
	scrolled_window.set_policy(gtk.POLICY_AUTOMATIC, gtk.POLICY_AUTOMATIC)
	box1.pack_start(scrolled_window)
	scrolled_window.show()
	box2 = gobject.new(gtk.VBox())
	box2.set_border_width(5)
	scrolled_window.add_with_viewport(box2)
	box2.show()

	lab = gtk.Label("[" + sr_dev_path + "]")
	lab.show()
	box2.pack_start(lab)

	k = buttons.keys()
	k.sort()
	for i in k:
		button = gobject.new(gtk.Button, label=i)

		if buttons[i]:
			button.connect("clicked", buttons[i])
		else:
			button.set_sensitive(False)
		box2.pack_start(button)
		button.show()

	separator = gobject.new(gtk.HSeparator())
	box1.pack_start(separator, expand=False)
	separator.show()
	box2 = gobject.new(gtk.VBox(spacing=10))
	box2.set_border_width(5)
	box1.pack_start(box2, expand=False)
	box2.show()
	button = gtk.Button(stock='gtk-close')
	button.connect("clicked", do_exit)
	button.set_flags(gtk.CAN_DEFAULT)
	box2.pack_start(button)
	button.grab_default()
	button.show()
	win.show()



### ROUTE/COORDINATES & KML HANDLING ### --------------------------------------------------------

def heading (dlongitude, dlatitude):
    q23 = 0.
    dy=dlongitude
    dx=dlatitude
    if dx < 0.:
        q23 = 180.
    if abs(dx) > 0.:
        h = q23 + 180.*math.atan(dy/dx)/math.pi
    else:
        if dy > 0.:
            h = 90.
        else:
            h = -90.
    h = 90.-h
    if h < 0:
        h = h+360
    return h

def distance_on_unit_sphere(long1, lat1, long2, lat2):

    earth_radius = 6373000  # in m
## http://en.wikipedia.org/wiki/Earth_radius
## http://www.johndcook.com/python_longitude_latitude.html

    # Convert latitude and longitude to 
    # spherical coordinates in radians.
    degrees_to_radians = math.pi/180.0
        
    # phi = 90 - latitude
    phi1 = (90.0 - lat1)*degrees_to_radians
    phi2 = (90.0 - lat2)*degrees_to_radians
        
    # theta = longitude
    theta1 = long1*degrees_to_radians
    theta2 = long2*degrees_to_radians
        
    # Compute spherical distance from spherical coordinates.
        
    # For two locations in spherical coordinates 
    # (1, theta, phi) and (1, theta, phi)
    # cosine( arc length ) = 
    #    sin phi sin phi' cos(theta-theta') + cos phi cos phi'
    # distance = rho * arc length
    
    cos = (math.sin(phi1)*math.sin(phi2)*math.cos(theta1 - theta2) + 
           math.cos(phi1)*math.cos(phi2))
    arc = math.acos( cos )

    # Remember to multiply arc by the radius of the earth 
    # in your favorite set of units to get length.
    return arc*earth_radius


def setup_rider (name, distance, longitude, latitude, elevation, grade, heading):
              
    altitude=elevation+40.
    dt=1.0

    kml = (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<kml ' + kml_extensions + '>\n'
        ' <Document>\n'
	' <Style id="sn_cycling">\n'
        '   <IconStyle>\n'
        '    <scale>1.2</scale>\n'
        '    <Icon>\n'
        '     <href>http://maps.google.com/mapfiles/kml/shapes/cycling.png</href>\n'
        '     </Icon>\n'
        '    <hotSpot x="0.5" y="0" xunits="fraction" yunits="fraction"/>\n'
        '   </IconStyle>\n'
        '   <ListStyle>\n'
        '   </ListStyle>\n'
	'  </Style>\n'
	'  <Style id="sh_cycling">\n'
        '   <IconStyle>\n'
        '   <scale>1.4</scale>\n'
        '   <Icon>\n'
        '    <href>http://maps.google.com/mapfiles/kml/shapes/cycling.png</href>\n'
        '   </Icon>\n'
        '   <hotSpot x="0.5" y="0" xunits="fraction" yunits="fraction"/>\n'
        '   </IconStyle>\n'
        '   <ListStyle>\n'
        '   </ListStyle>\n'
	'  </Style>\n'
	'  <StyleMap id="msn_cycling">\n'
        '   <Pair>\n'
        '    <key>normal</key>\n'
        '    <styleUrl>#sn_cycling</styleUrl>\n'
        '   </Pair>\n'
        '   <Pair>\n'
        '    <key>highlight</key>\n'
        '    <styleUrl>#sh_cycling</styleUrl>\n'
        '   </Pair>\n'
	'  </StyleMap>\n'
        '  <Placemark id="pmr1">\n'
        '    <name>RiderStart</name>\n'
        '    <Point>\n'
        '      <coordinates>%f,%f</coordinates>\n' %(longitude, latitude) +
        '    </Point>\n'
        '    <LookAt id="riderview">\n'
        '      <longitude>%f</longitude>\n'
        '      <latitude>%f</latitude>\n'
        '      <altitude>%f</altitude>\n'
        '      <heading>%f</heading>\n'
        '      <tilt>75</tilt>\n'
        '      <range>400</range>\n'
        '      <altitudeMode>absolute</altitudeMode>\n'
        '    </LookAt>\n' %(longitude,latitude,altitude,heading) +
        '    <styleUrl>#msn_cycling</styleUrl>\n'
        '  </Placemark>\n'
#	'  <ScreenOverlay id="HUD">\n'
#	'     <name>Speed: 99km/h</name>\n'
#	'     <visibility>1</visibility>\n'
#	'     <color>ff0000ff</color>\n'
#	'     <overlayXY x="0.5" y="0.5" xunits="fraction" yunits="fraction"/>\n'
#	'  </ScreenOverlay>\n'
        ' </Document>\n'
        '</kml>\n' ) 

    return kml

def update_rider (name, distance, longitude, latitude, elevation, grade, heading):
	global rider_view_range
	global rider_view_tilt
	global rider_view_height
              
	altitude=elevation+rider_view_height
	dt=1.0

	kml = (
		'<?xml version="1.0" encoding="UTF-8"?>\n'
		'<kml ' + kml_extensions + '>\n'
		'<NetworkLinkControl>\n'
		' <Update>\n'
		'  <targetHref>%s</targetHref>\n'%update_target +
		'  <Change>\n'
		'   <Placemark targetId="pmr1">\n'
		'    <name>"Rider at %s"</name>\n'%name +
		'    <Point>\n'
		'      <coordinates>%f,%f</coordinates>\n' %(longitude, latitude) +
		'    </Point>\n'
		'    <LookAt>\n'
		'      <longitude>%f</longitude>\n'
		'      <latitude>%f</latitude>\n'
		'      <altitude>%f</altitude>\n'
		'      <heading>%f</heading>\n'
		'      <tilt>%f</tilt>\n'
		'      <range>%f</range>\n'
		'      <altitudeMode>absolute</altitudeMode>\n'
		'    </LookAt>\n' %(longitude,latitude,altitude,heading,rider_view_tilt,rider_view_range) +
		'   </Placemark>\n'
		'  </Change>\n'
		' </Update>\n'
		'</NetworkLinkControl>\n'
		'</kml>\n' ) 

##	f=open(setup_link_file, 'w')
##	f.write('<?xml version="1.0" encoding="UTF-8"?>\n'
##		'<kml ' + kml_extensions + '>\n'
##		'<NetworkLink>\n'
##		' <name>Update</name>\n'
##		' <description>Bike Trainer Rider Update Link\n2009 (C) by PyZahl</description>\n'
##		' <visibility>1</visibility>\n'
##		' <refreshVisibility>1</refreshVisibility>\n'
##		' <flyToView>0</flyToView>\n'
##		' <Link>\n'
##		'  <href>%s</href>\n'%update_link +
##		'  <refreshMode>onInterval</refreshMode>\n'
##		'  <refreshInterval>1</refreshInterval>\n'
##		' </Link>\n'
##		'<NetworkLink>\n'
##		' <name>Update Rider View</name>\n'
##		' <description>Bike Trainer Rider Update Link\n2009 (C) by PyZahl</description>\n'
##		' <visibility>1</visibility>\n'
##		' <refreshVisibility>1</refreshVisibility>\n'
##		' <flyToView>1</flyToView>\n'
##		' <Link>\n'
##		'  <href>%s</href>\n'%setup_link +
##		'  <refreshMode>onInterval</refreshMode>\n'
##		'  <refreshInterval>1</refreshInterval>\n'
##		' </Link>\n'
##		'</NetworkLink>\n'
##		' <LookAt>\n'
##		'    <longitude>%f</longitude>\n'
##		'    <latitude>%f</latitude>\n'
##		'    <altitude>%f</altitude>\n'
##		'    <heading>%f</heading>\n'
##		'    <tilt>%f</tilt>\n'
##		'    <range>%f</range>\n'
##		'    <altitudeMode>absolute</altitudeMode>\n'
##		'  </LookAt>\n' %(longitude,latitude,altitude,heading,rider_view_tilt,rider_view_range) +
##		'</NetworkLink>\n'
##		'</kml>\n')
##	f.close

	return kml

def setup_data_files():
    print 'GoogleEarth Network Link Update File\n'
    print 'Content-Type: application/vnd.google-earth.kml+xml\n'

    f=open(setup_link_file, 'w')
    f.write('<?xml version="1.0" encoding="UTF-8"?>\n'
            '<kml ' + kml_extensions + '>\n'
            '<NetworkLink>\n'
	    ' <refreshVisibility>1</refreshVisibility>\n'
            ' <name>Update</name>\n'
            ' <description>Bike Trainer Rider Update Link\n2009 (C) by PyZahl</description>\n'
            ' <visibility>1</visibility>\n'
            ' <refreshVisibility>1</refreshVisibility>\n'
            ' <flyToView>1</flyToView>\n'
            ' <Link>\n'
            '  <href>%s</href>\n'%update_link +
            '  <refreshMode>onInterval</refreshMode>\n'
            '  <refreshInterval>1</refreshInterval>\n'
            ' </Link>\n'
            '</NetworkLink>\n'
##            '<NetworkLink>\n'
##            ' <name>Update Rider View</name>\n'
##            ' <description>Bike Trainer Rider Update Link\n2009 (C) by PyZahl</description>\n'
##            ' <visibility>1</visibility>\n'
##            ' <refreshVisibility>1</refreshVisibility>\n'
##            ' <flyToView>1</flyToView>\n'
##            ' <Link>\n'
##            '  <href>%s</href>\n'%setup_link +
##            '  <refreshMode>onInterval</refreshMode>\n'
##            '  <refreshInterval>1</refreshInterval>\n'
##            ' </Link>\n'
##            '</NetworkLink>\n'
            '</kml>\n')
    f.close

    f=open(load_rider, 'w')
    f.write('<?xml version="1.0" encoding="UTF-8"?>\n'
            '<kml ' + kml_extensions + '>\n'
            '<NetworkLink>\n'
            ' <name>Loads Rider at Start</name>\n'
            ' <Link>\n'
            '  <href>%s</href>\n'%update_target +
            ' </Link>\n'
            '</NetworkLink>\n'
            '</kml>\n')
    f.close

def smooth (section):
	avg = array (section[0])
	n = 1
	for x in section[1:]:
		avg = avg + array (x)
		n = n+1
	avg = avg / n
	return avg.tolist()
    
def read_and_calculate_track (route):
    
    track_points = []

    f=open (route+'.kml', "r")
    line = f.readline()
    while line.find('<coordinates>') < 0:
        line = f.readline()

#    print line

    line = f.readline()
    coord_sets = line.split(' ')
    f.close ()

    i = 0  # index
    s = 0. # segment length
    dh= 0. # segment climb
    g = 0. # grade
    h = 0. # heading

    for coord in coord_sets:
        if coord.find('</coordinates>') < 0:
            p = coord.split(',')
            lon = float(p[0])
            lat = float(p[1])
            ele = float(p[2])
            ds = 0.
            dh = 0.
            g = 0.
            if i > 0 and track_points[i-1][1]-lon <> 0. and track_points[i-1][2]-lat <> 0.:
                ds = distance_on_unit_sphere(track_points[i-1][1], track_points[i-1][2], lon, lat)
                s = s + ds
                dh = ele - track_points[i-1][3]
                if ds > 1.:
                    g = 100.*dh/ds
                    h = heading (lat-track_points[i-1][2], lon-track_points[i-1][1])

            track_points.append ((s, lon, lat, ele, g, h))
            print 'tp[%d]:'%i +' dist=%f m, %f,%f, ele=%f m, %f, %f'%track_points[i] + '%' + ', dh: %f'%dh
            i=i+1

    return track_points


def interpolate_position(distance, route, track_points):
    k=1
    i=k+1
    i1=i2=k
    tpv=track_points[0]
#    print 'looking for %f m'%distance
    for tp in track_points[k+1:]:
        if tp[0] >= distance:
#            print 'tp[%d]:'%i + ' dist=%f m, %f,%f, ele=%f m, g=%f, h=%f'%tp
            i2=i
            i1=i-1
            p1 = array(tpv)
            p2 = array(tp)
	    p1s = smooth(track_points[i1-k:i1+k])
	    p2s = smooth(track_points[i2-k:i2+k])
	    p1[3]=p1s[3]
	    p1[4]=p1s[4]
	    p1[5]=p1s[5]
	    p2[3]=p2s[3]
	    p2[4]=p2s[4]
	    p2[5]=p2s[5]
	    if abs(tp[0]-tpv[0]) > 0:
		    p =  p1+(p2-p1)*(1.-(tp[0]-distance)/(tp[0]-tpv[0]))
		    return p.tolist()
	    return tp
        tpv = tp
        i=i+1

def move_rider(distance, route, track_points):
	global rider_update_distance 
	global rider_last 
	tp = interpolate_position(distance, route, track_points)
	if abs (distance - rider_last) > rider_update_distance:
		print tp #'dist=%f m, %f,%f, ele=%f m, g=%f, h=%f'%tp
		f = open (update_link_file, "w")
		f.write (update_rider (route+' ['+str(tp[0]/1000.)+'km, '+str(tp[4])+'%]', tp[0], tp[1], tp[2], tp[3], tp[4], tp[5]))
		f.close ()
		rider_last = distance
	return tp

def start_preview_ride(route, track_points):
    i=0
    tp = track_points[0]
    f = open (update_target_file, "w")
    f.write (setup_rider (route+' ['+str(i)+','+str(tp[0])+'m]', tp[0], tp[1], tp[2], tp[3], tp[4], tp[5]))
    f.close ()
    
    for tp in track_points:
        print 'dist=%f m, %f,%f, ele=%f m, g=%f, h=%f'%tp
        f = open (update_link_file, "w")
        f.write (update_rider (route+' ['+str(i)+','+str(tp[0])+'m, '+str(tp[4])+'%]', tp[0], tp[1], tp[2], tp[3], tp[4], tp[5]))
        f.close ()
        time.sleep(0.7)
        i=i+1
    
    print 'ride done.\n'

## MAIN ##

setup_data_files ()
track_points = read_and_calculate_track (route)
rider_last = 0.

f = open (route+".list", "w")
for tp in track_points:
    f.write('%f %f %f %f %f %f\n'%tp)


rider_view_range = 90.
rider_view_tilt  = 80.
rider_view_height = 25.

tp = track_points[0]
f = open (update_target_file, "w")
f.write (setup_rider (route+' [0, '+str(tp[0])+'m]', tp[0], tp[1], tp[2], tp[3], tp[4], tp[5]))
f.close ()

#print interpolate_position(2000, route, track_points)
#start_preview_ride (route, track_points)

osd_text = "<span foreground='red'>Speed:</span>  --.--mph\n"
osd_win = osd (osd_text, "#000000", "#80ff80",
	       pango.FontDescription("sans serif 48"),
	       use_markup=True, drop_shadow=True, ellipsize=pango.ELLIPSIZE_END)
osd_win.move(gdk.screen_width()/2 - osd_win.width/2, gdk.screen_height() - osd_win.height - 10)
osd_win.show()

n_smooth = 1
hskl = 1.0

grade = 100. # grade in %  use map (m climb / 100m)
mrider = 80.
mg_rider  = mrider*9.81 # 80kg rider+bike
rider_draft = 0.

readings = 1.
moving_time = 0.
time_last_reading = 0.
distance = 0.
distance_wheel = 0.
elevation = 0.
climb = 0.
map_elevation = 0.
speed_rel_av = 0.
speed_dt_hist = [0., 0., 0., 0., 0., 0., 0.]
speed_av = 0.
speed_max = 0.
power_av = 0.
power_max = 0.

rounds = 0
rounds_flg = 0

offset_mutex = 0
magic = open_sranger()
print ("Magic:", magic)
get_status()
create_main_window()
gobject.timeout_add(updaterate, get_status)	

gobject.timeout_add (updaterate, check_dsp_speedometer)

gtk.main()
print ("Byby.")

