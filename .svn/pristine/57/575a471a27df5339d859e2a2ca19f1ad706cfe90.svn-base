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

#import GtkExtra
import struct
import array

import math

# Set here the SRanger dev to be used:
sr_dev_path = "/dev/sranger_mk2_0"

num_symbols = 0
coff_fname = ""

symbols = []
address = []
memtype = []
stclass = []

updaterate = 80	# update time watching the SRanger in ms

wins = {}

def delete_event(win, event=None):
	win.hide()
	# don't destroy window -- just leave it hidden
	return True


# open SRanger, read magic offsets (look at FB_spm_dataexchange.h -> SPM_MAGIC_DATA_LOCATIONS)
def open_sranger():
	sr = open (sr_dev_path, "rw")
	sr.seek (0x800000>>1, 1)
	magic_fmt = "<HH"
	magic = struct.unpack (magic_fmt, sr.read (struct.calcsize (magic_fmt)))
	sr.close ()
	return magic


def read_coff_section(start):
	sr = open (sr_dev_path, "rw")
	sr.seek (start>>1, 1)
	sec_hdr_fmt = "<HHHHH"
	section = struct.unpack (sec_hdr_fmt, sr.read (struct.calcsize (sec_hdr_fmt)))
	sr.close ()
	return section


def read_L(start):
	sr = open (sr_dev_path, "rw")
	sr.seek (start>>1, 1)
	fmt = "<HH"
	l = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
	sr.close ()
	return l

def read_32(start):
	sr = open (sr_dev_path, "rw")
	sr.seek (start>>1, 1)
	fmt = "<HH"
	l = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
	sr.close ()
	return l[0]+(l[1]<<16)

def read_string(start):
	sr = open (sr_dev_path, "rw")
	sr.seek (start>>1, 1)
	block = sr.read (256)
	sr.close ()
	m=0
	for i in range(0, 256):
		if block[i] == '\0':
			break;
		m += 1
	block = block[0:m]
	return block


def read_meta():
	global num_symbols
	global coff_fname
# skip magic
        print "Read and skip COFF sections"
        a = 0x800004
	    
# read/skip sections
        for i in range(0, magic[1]):
		print "Read COFF Sec Hdr #", i
		s = read_coff_section (a)
		a += (s[2]+(s[1]<<16))*2 + 10
		print "Sec [s,l,a]: ", s

# skip entry point
        print "Skip Entry Point"
	a += 4

# read coff file name
        s = read_string(a)
	a += len(s)+1
	if a&1:
		a += 1
	print s, len(s), a
	coff_fname = s

# skip checksum
	a += 8

# #symbols
        x = read_L (a)
        num_symbols = x[0]
	print "Num Symbols: ", num_symbols

	a += 4

        print "Reading symbols"
	for i in range(0, num_symbols):
		s = read_string(a)
		symbols.append(s)
		a += len(s)+1
		if a&1 == 1:
			a += 1

# adresses
        print "Reading adresses"
	for i in range(0, num_symbols):
		x = read_L (a)
		address.append(x[0]+(x[1]<<16))
		a += 4

# mem types
        print "Reading mem types"
	for i in range(0, num_symbols):
		x = read_L (a)
		memtype.append(x[0])
		a += 2

# store class
        print "Reading storage classes"
	for i in range(0, num_symbols):
		x = read_L (a)
		stclass.append(x[0])
		a += 2

# print
#	for i in range(0, num_symbols):
#		print symbols[i], address[i], memtype[i], stclass[i]



# update DSP setting parameter
def int_param_update(_sym):
	param_address = _adj.get_data("int_param_address")
	param = int (_adj.get_data("int_param_multiplier")*_adj.value)
	sr = open (sr_dev_path, "wb")
	sr.seek (param_address, 1)
	sr.write (struct.pack ("<h", param))
	sr.close ()
	


def make_menu_item(name, _object, callback, value, identifier):
	    item = gtk.MenuItem(name)
	    item.connect("activate", callback, value, identifier)
	    item.show()
	    return item
 
def toggle_flag(w, mask):
	sr = open (sr_dev_path, "wb")
	if w.get_active():
		sr.seek (magic[5], 1)
	else:
		sr.seek (magic[5]+1, 1)
	sr.write (struct.pack ("<h", mask))
	sr.close ()
	get_status()



def do_exit(button):
        gtk.main_quit()

def destroy(*args):
        gtk.main_quit()


# create info dialog
def create_info(_button):
	name = "SR-MK2-NG Magic / Flash Info"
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

		lab = gobject.new(gtk.Label, label="# COFF Sections: %04X" %magic[1])
		box2.pack_start(lab)
		lab.show()
		
		lab = gobject.new(gtk.Label, label="COFF File Name: %s" %coff_fname)
		box2.pack_start(lab)
		lab.show()


		lab = gobject.new(gtk.Label, label="# Symbols: %d" %num_symbols)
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


(
    COLUMN_WATCH,
    COLUMN_SYMBOL,
    COLUMN_I,
    COLUMN_ADDRESS,
    COLUMN_MTYPE,
    COLUMN_SCLASS,
    COLUMN_SIZE,
    COLUMN_DATA
) = range(8)

def watch_toggled(cell, path, model):
        # get toggled iter
        iter = model.get_iter((int(path),))
        fixed = model.get_value(iter, COLUMN_WATCH)

        # do something with the value
        fixed = not fixed

        # set new value
        model.set(iter, COLUMN_WATCH, fixed)

#	if fixed:
#		enable watch
#	else:
#		disable watch

# create symbols dialog
def create_list_symbols(_button):
	name = "SR-MK2-NG: %s" %num_symbols + " Symbols, COFF-file: %s" %coff_fname

	if not wins.has_key(name):
		win = gobject.new(gtk.Window,
				  type=gtk.WINDOW_TOPLEVEL,
				  title=name,
				  allow_grow=True,
				  allow_shrink=True,
				  border_width=10)
		wins[name] = win
		win.set_size_request(600, 600)
		win.connect("delete_event", delete_event)

		box1 = gobject.new(gtk.VBox())
		win.add(box1)
		box1.show()

		box2 = gobject.new(gtk.VBox(spacing=0))
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()
		
		sw = gtk.ScrolledWindow()
		sw.set_shadow_type(gtk.SHADOW_ETCHED_IN)
		sw.set_policy(gtk.POLICY_NEVER, gtk.POLICY_AUTOMATIC)
		box2.pack_start(sw)
		sw.show()

		# create tree view
		# add columns to the tree view
		symlist = gtk.ListStore(
			gobject.TYPE_BOOLEAN,
			gobject.TYPE_STRING,
			gobject.TYPE_UINT,
			gobject.TYPE_STRING,
			gobject.TYPE_UINT,
			gobject.TYPE_UINT,
			gobject.TYPE_UINT,
			gobject.TYPE_STRING)
		

		treeview = gtk.TreeView(symlist)
		treeview.set_rules_hint(True)
		treeview.set_search_column(COLUMN_SYMBOL)
		
		sw.add(treeview)
		treeview.show()

		# column for fixed toggles
		renderer = gtk.CellRendererToggle()
		renderer.connect('toggled', watch_toggled, symlist)
		column = gtk.TreeViewColumn('Watch', renderer, active=COLUMN_WATCH)
#		column.set_sizing(gtk.TREE_VIEW_COLUMN_WATCH)
		column.set_fixed_width(10)
		column.set_sort_column_id(COLUMN_WATCH)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('Symbol', gtk.CellRendererText(), text=COLUMN_SYMBOL)
		column.set_sort_column_id(COLUMN_SYMBOL)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('i', gtk.CellRendererText(), text=COLUMN_I)
		column.set_sort_column_id(COLUMN_I)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('Address', gtk.CellRendererText(), text=COLUMN_ADDRESS)
		column.set_sort_column_id(COLUMN_ADDRESS)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('MType', gtk.CellRendererText(), text=COLUMN_MTYPE)
		column.set_sort_column_id(COLUMN_MTYPE)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('SClass', gtk.CellRendererText(), text=COLUMN_SCLASS)
		column.set_sort_column_id(COLUMN_SCLASS)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('Size', gtk.CellRendererText(), text=COLUMN_SIZE)
		column.set_sort_column_id(COLUMN_SIZE)
		treeview.append_column(column)

		column = gtk.TreeViewColumn('Data', gtk.CellRendererText(), text=COLUMN_DATA)
		column.set_sort_column_id(COLUMN_DATA)
		treeview.append_column(column)

		
		for i in range(0, num_symbols):
			iter = symlist.append()
			data = read_L(address[i])
			symlist.set(iter,
				    COLUMN_WATCH, 0,
				    COLUMN_SYMBOL, symbols[i],
				    COLUMN_I, i,
				    COLUMN_ADDRESS, "%06x" %(address[i]),
				    COLUMN_MTYPE, memtype[i],
				    COLUMN_SCLASS, stclass[i],
				    COLUMN_SIZE, 2,
				    COLUMN_DATA, "L:%04x"%data[0]+" H:%04x" %data[1]+" W: %d"%data[0] 
				    )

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

def create_main_window():
	buttons = {
		   "Magic Info": create_info,
		   "List Symbols": create_list_symbols,
	   	 }
	win = gobject.new(gtk.Window,
	             type=gtk.WINDOW_TOPLEVEL,
                     title='SR-MK2-NG Symbol Debugger '+version,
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

print ("\nSR-MK2-NG Symbolic Debugger/Data inspector\n")
magic = open_sranger()
print ("Flash Magic, Num Sections:", magic)

read_meta()

create_main_window()

gtk.main()
print ("Byby.")

