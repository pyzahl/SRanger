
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

#include "BK_statemaschine.h"
#include "BK_analog.h"

extern SPM_STATEMACHINE state;
extern SPM_PI_FEEDBACK  feedback;
extern ANALOG_VALUES    analog;
extern MOVE_OFFSET      move;
extern AREA_SCAN        scan;
extern PROBE            probe;
extern AUTOAPPROACH     autoapp;
extern CR_OUT_PULSE     CR_out_pulse;
extern CR_GENERIC_IO    CR_generic_io;

extern	void asm_calc_setpoint_log ();
extern	void asm_calc_setpoint_lin ();

/*
 *	DSP idle loop, runs for ever, returns never !!!!
 *  ============================================================
 *	Main of the DSP State Maschine
 *      - State Status "STMMode", heartbeat
 *      - manage process commands via state, 
 *        this may change the state
 *      - enable/disable of all tasks
 */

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

//int *extmem = (int*)0xc000;

int setpoint_old = 0;

int AIC_stop_mode = 0;
int sleepcount = 0;

#define	TIM1	0x30

int wheel = 0;
DSP_ULONG wheel_round_i = 0L;
DSP_ULONG wheel_dt = 0L;

void dsp_idle_loop (void){
	CR_generic_io.peak_count_cur=0L;

	for(;;){	/* forever !!! */

		wheel_dt = state.BLK_count - wheel_round_i;
		if (Port0 & 1)
			wheel = 0;
		else
			if (wheel == 0 && wheel_dt > 1499L){
				wheel = 1;	
				CR_generic_io.peak_count = wheel_dt;
				CR_generic_io.peak_count_cur++;
				wheel_round_i = state.BLK_count;
			}
		CR_generic_io.count = state.BLK_count;

#if 0
		/* Sate Machines heartbeat... */
		if (state.BLK_count >= state.BLK_Ncount){
			state.BLK_count=0L;
			++state.DSP_time;
			if (++state.DSP_tens == 10){
				state.mode ^= MD_BLK;
				state.DSP_tens = 0;
			}
		}
#endif
		/* state change request? */
		if (state.set_mode){
				state.mode |= state.set_mode;
				state.set_mode = 0;
		}
		if (state.clr_mode){
				state.mode &= ~state.clr_mode;
				state.clr_mode = 0;
		}

#if 1

		/* Start CoolRunner IO pulse ? */
		if (CR_out_pulse.start)
			init_CR_out_pulse ();
		if (CR_out_pulse.stop)
			stop_CR_out_pulse ();

		

		/* Do CoolRunner generic IO ? */
		if (CR_generic_io.start){
			if (CR_generic_io.pflg){ // RateMeter Mode
				switch (CR_generic_io.pflg){
				case 1: setup_counter(); restart_counter(); CR_generic_io.pflg=2; /* extmem[1]=0; */ break;
				case 2: update_count(); 
					if (CR_generic_io.rw & 1){
						if (CR_generic_io.xtime > CR_generic_io.peak_holdtime){
							CR_generic_io.peak_count = CR_generic_io.peak_count_cur;
							CR_generic_io.peak_count_cur = CR_generic_io.count;
							CR_generic_io.xtime = 0L;
//							++extmem[1];
						}
						if (CR_generic_io.count > CR_generic_io.peak_count_cur) 
							CR_generic_io.peak_count_cur = CR_generic_io.count;
					}
/*
					extmem[0] = CR_generic_io.rw;
					extmem[2] = 0xEEEE;
					extmem[3] = 0xffff;
					extmem[4] = 0x1234;
*/
					break;
				}
			} else {
				switch (CR_generic_io.port){
				case 0: CR_generic_io.data_lo = Port0; break;
				case 1: CR_generic_io.data_lo = Port1; break;
				case 2: CR_generic_io.data_lo = Port2; break;
				case 3: CR_generic_io.data_lo = Port3; break;
				case 4: Port4 = CR_generic_io.data_lo; break;
				case 5: Port5 = CR_generic_io.data_lo; break;
				case 6: Port6 = CR_generic_io.data_lo; break;
				case 7: CR_generic_io.data_lo = Port7;
					CR_generic_io.data_hi = Port8; break;
				case 9: Port9 = CR_generic_io.data_lo; break;
				case 10: PortA = CR_generic_io.data_lo; break;
				}
				CR_generic_io.start=0;
			}
		}
#endif
	} /* repeat idle loop forever... */
}
