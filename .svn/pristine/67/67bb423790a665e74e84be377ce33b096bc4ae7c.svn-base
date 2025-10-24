/* SRanger and Gxsm - Gnome X Scanning Microscopy Project
 * universal STM/AFM/SARLS/SPALEED/... controlling and
 * data analysis software
 *
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001,2002 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home:
 * DSP part:  http://sranger.sf.net
 * Gxsm part: http://gxsm.sf.net
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.
 */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

#include "BK_dataexchange.h"
#include "dataprocess.h"

/* compensate for X AIC pipe delay */
#define NULL ((void *) 0)
#define PIPE_LEN (23)

extern SPM_STATEMACHINE state;
extern SPM_PI_FEEDBACK  feedback;
extern ANALOG_VALUES    analog;
extern PROBE            probe;
extern DATA_FIFO_EXTERN probe_datafifo;
extern MOVE_OFFSET      move;
extern AREA_SCAN        scan;
extern CR_GENERIC_IO    CR_generic_io;

ioport   unsigned int Port0;  /*CPLD port*/
ioport   unsigned int Port1;  /*CPLD port*/
ioport   unsigned int Port2;  /*CPLD port*/
ioport   unsigned int Port3;  /*CPLD port*/
ioport   unsigned int Port4;  /*CPLD port*/
ioport   unsigned int Port5;  /*CPLD port*/
ioport   unsigned int Port6;  /*CPLD port*/
ioport   unsigned int Port7;  /*CPLD port*/
ioport   unsigned int Port8;  /*CPLD port*/
ioport   unsigned int Port9;  /*CPLD port*/
ioport   unsigned int PortA;  /*CPLD port*/

#define PROBE_READY         0
#define PROBE_START_RAMP    1
#define PROBE_START_LOCKIN  2
#define PROBE_RUN_RAMP      10
#define PROBE_RUN_LOCKIN    11
#define PROBE_FINISH        20



// pi=acos(0)*2; for(i=0; i<512; ++i) { if(i%8==0) printf("\n\t"); printf("%6d, ",int(40000.5+(2^15-1)*sin(2*pi*i/512.))-40000); }

//  pi=acos(0)*2; for(i=0; i<1024; ++i) { if(i%8==0) printf("\n\t"); printf("%6d, ",int(40000.5+(2^15-1)*sin(2*pi*i/1024.))-40000); }


/* AIC DELAYS */
#define AIC_DELAY_IN0 18
#define AIC_DELAY_IN1 18
#define AIC_DELAY_IN2 18
#define AIC_DELAY_IN3 18
#define AIC_DELAY_IN4 18
#define AIC_DELAY_IN5 2

#define AIC_DELAY_OUT0 18
#define AIC_DELAY_OUT1 18
#define AIC_DELAY_OUT2 18
#define AIC_DELAY_OUT3 18
#define AIC_DELAY_OUT4 18
#define AIC_DELAY_OUT5 2
#define AIC_DELAY_OUT6 18
#define AIC_DELAY_OUT7 18

// Dummy Delay
void dummy(){;}

// setup GateTime/mode and open gate
void setup_counter(){ // update count and restart
	PortA = CR_generic_io.gatetime; // set gate time counter value
	dummy ();
	Port4 = 1; // open hard gate (wired to In0)
}

// close Gate
void close_counter(){ // update count and restart
	Port4 = 0; // close hard gate (wired to In0)
}

// update GateTime/mode, reset SR-CoolRunner Counter and restart Timer
void restart_counter(){ // update count and restart
	Port9 = CR_generic_io.mode; // set timer mode (gate time range)
	dummy();
	Port9 = 0; // start timer and counting
}

// read SR-CoolRunner Counter and restart Timer
void update_count(){ // update count and restart
	union { unsigned int i[2]; unsigned long l; } cnt;
	int status;
	status = Port3;
	CR_generic_io.rw = status;
	dummy();
	if (status & 1){ // poll status, ready?
		cnt.i[1] = Port7;
		cnt.i[0] = Port8;
		CR_generic_io.count = cnt.l;
		++CR_generic_io.xtime;
		restart_counter();
	}
}

