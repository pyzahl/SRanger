#!/usr/bin/env python

from gtk import *
import GtkExtra
import struct
import array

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
	create_fir_edit(_button, magic[14], "FIR Rigth Front")

def create_fir_edit_lf(_button):
	create_fir_edit(_button, magic[15], "FIR Left Front")

def create_fir_edit_rr(_button):
	create_fir_edit(_button, magic[16], "FIR Right Rear")

def create_fir_edit_lr(_button):
	create_fir_edit(_button, magic[17], "FIR Left Rear")

def create_gain_edit_out(_button):
	create_gain_edit(_button, magic[13]+1+3*8, "AIC Gain")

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

# create FIR editor for FIR at fir_address and with name
def create_fir_edit(_button, fir_address, name):
	if not wins.has_key(name):
		win = GtkWindow()
		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = GtkVBox()
		win.add(box1)
		box1.show()

		box2 = GtkVBox(spacing=0)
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
		
		hbox = GtkHBox()
		box2.pack_start(hbox)
		hbox.show()

		lab = GtkLabel("Tap Delay [ms]")
		hbox.pack_start(lab)
		lab.show()
		lab = GtkLabel("Tap Gain")
		hbox.pack_start(lab)
		lab.show()

		delay_max = 2048/22.000 # ms (0...2047) / 22.000kHz
		delay_fac = 22.000
		gain_max  = 1.02 # 0...32767 / Q15
		gain_fac  = 32767.0

		# create scales for delay and gain for all taps...
		for tap in range(0,7):
			hbox = GtkHBox()
			box2.pack_start(hbox)
			hbox.show()

			adjustment = GtkAdjustment(delay[tap]/delay_fac, 0, delay_max, 0.1, 1, 1)
			scale = GtkHScale(adjustment)
			scale.set_usize(150, 30)
			scale.set_update_policy(UPDATE_DELAYED)
			scale.set_digits(1)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment.set_data("fir_param_address", fir_address+tap) 
			adjustment.set_data("fir_param_multiplier", delay_fac) 
			adjustment.connect("value-changed", fir_param_update)
			
			adjustment = GtkAdjustment(gain[tap]/gain_fac, 0, gain_max, 0.001, 0.02, 0.02)
			scale = GtkHScale(adjustment)
			scale.set_usize(150, 30)
			scale.set_update_policy(UPDATE_DELAYED)
			scale.set_digits(3)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment.set_data("fir_param_address", fir_address+tap+7) 
			adjustment.set_data("fir_param_multiplier", gain_fac) 
			adjustment.connect("value-changed", fir_param_update)

		separator = GtkHSeparator()
		box1.pack_start(separator, expand=FALSE)
		separator.show()

		box2 = GtkVBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = GtkButton("close")
		button.connect("clicked", win.hide)
		box2.pack_start(button)
		button.set_flags(CAN_DEFAULT)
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

	# set mode MD_AIC_RECONFIG (==8)
	sr = open ("/dev/sranger0", "wb")
	sr.seek (magic[4], 1)
	sr.write (struct.pack (">h", 8))
	sr.close ()


# create Gain edjustments
def create_gain_edit(_button, dbgain_address, name):
	if not wins.has_key(name):
		win = GtkWindow()
		wins[name] = win
		win.connect("delete_event", delete_event)
		win.set_title(name)
		
		box1 = GtkVBox()
		win.add(box1)
		box1.show()

		box2 = GtkVBox(spacing=0)
		box2.set_border_width(10)
		box1.pack_start(box2)
		box2.show()

		# get current Gain parameters
		sr = open ("/dev/sranger0", "rw")
		sr.seek (dbgain_address, 1)
		fmt = ">hhhhhhhh"
		dbgain  = struct.unpack (fmt, sr.read (struct.calcsize (fmt)))
		sr.close ()

		print ("Adr:", dbgain_address)
		print ("Gain:", dbgain)
		
		hbox = GtkHBox()
		box2.pack_start(hbox)
		hbox.show()

		lab = GtkLabel("In Gain [dB]")
		hbox.pack_start(lab)
		lab.show()

		lab = GtkLabel("Out Gain [dB]")
		hbox.pack_start(lab)
		lab.show()

		# create scales for delay and gain for all taps...
		for aic in range(0,8):
			hbox = GtkHBox()
			box2.pack_start(hbox)
			hbox.show()
			
			lab = GtkLabel("AIC"+str(aic))
			hbox.pack_start(lab)
			lab.show()

			adjustment1 = GtkAdjustment(0, -40, 24, 1, 3, 0)
			scale = GtkHScale(adjustment1)
			scale.set_usize(150, 30)
			scale.set_update_policy(UPDATE_DELAYED)
			scale.set_digits(0)
			scale.set_draw_value(TRUE)
			hbox.pack_start(scale)
			scale.show()
			adjustment1.set_data("aic_dbgain_address", dbgain_address+aic) 
			adjustment1.connect("value-changed", aic_dbgain_update)

			adjustment2 = GtkAdjustment(0, -40, 24, 1, 3, 0)
			scale = GtkHScale(adjustment2)
			scale.set_usize(150, 30)
			scale.set_update_policy(UPDATE_DELAYED)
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

		separator = GtkHSeparator()
		box1.pack_start(separator, expand=FALSE)
		separator.show()

		box2 = GtkVBox(spacing=10)
		box2.set_border_width(10)
		box1.pack_start(box2, expand=FALSE)
		box2.show()
		
		button = GtkButton("close")
		button.connect("clicked", win.hide)
		box2.pack_start(button)
		button.set_flags(CAN_DEFAULT)
		button.grab_default()
		button.show()
	wins[name].show()

def do_exit(button):
	mainquit()

def create_main_window():
	buttons = {
		"AIC2 Right Front": create_fir_edit_rf,
		"AIC3 Left Front": create_fir_edit_lf,
		"AIC4 Right Rear": create_fir_edit_rr,
		"AIC5 Left Rear": create_fir_edit_lr,
		"AIC Gains": create_gain_edit_out,
   	}
	win = GtkWindow()
	win.set_name("main window")
	win.set_usize(200, 200)
	win.set_uposition(20, 20)
	win.connect("destroy", mainquit)
	win.connect("delete_event", mainquit)
	win.set_title("Sound Field Editor")
	box1 = GtkVBox(FALSE, 0)
	win.add(box1)
	box1.show()
	scrolled_window = GtkScrolledWindow()
	scrolled_window.set_border_width(10)
	scrolled_window.set_policy(POLICY_AUTOMATIC, POLICY_AUTOMATIC)
	box1.pack_start(scrolled_window)
	scrolled_window.show()
	box2 = GtkVBox()
	box2.set_border_width(10)
	scrolled_window.add_with_viewport(box2)
	box2.show()
	k = buttons.keys()
	k.sort()
	for i in k:
		button = GtkButton(i)
		if buttons[i]:
			button.connect("clicked", buttons[i])
		else:
			button.set_sensitive(FALSE)
		box2.pack_start(button)
		button.show()

	separator = GtkHSeparator()
	box1.pack_start(separator, expand=FALSE)
	separator.show()
	box2 = GtkVBox(spacing=10)
	box2.set_border_width(10)
	box1.pack_start(box2, expand=FALSE)
	box2.show()
	button = GtkButton("close")
	button.connect("clicked", do_exit)
	button.set_flags(CAN_DEFAULT)
	box2.pack_start(button)
	button.grab_default()
	button.show()
	win.show()
	

def main():
	rc_parse("soundfield_edit.py")
	print ("Magic:", magic)
	create_main_window()
	mainloop()
	print ("Byby.")

magic = open_sranger()
if __name__ == '__main__': main()
