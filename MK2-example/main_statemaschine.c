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

#include "main_statemaschine.h"
#include "dataprocess.h"
#include "ReadWrite_GPIO.h"

#ifdef WATCH_ENABLE
extern WATCH            watch;
#endif

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern CR_OUT_PULSE     CR_out_pulse;
extern CR_GENERIC_IO    CR_generic_io;
extern A810_CONFIG      a810_config;
extern DATA_SYNC_IO     data_sync_io;

extern	void asm_calc_mix_log ();

/*
 *	DSP idle loop, runs for ever, returns never !!!!
 *  ============================================================
 *	Main of the DSP State Maschine
 *      - State Status "STMMode", heartbeat
 *      - manage process commands via state, 
 *        this may change the state
 *      - enable/disable of all tasks
 */

void dsp_idle_loop (void){
	int i;
	extern unsigned short FreqDiv;
	extern unsigned short ADCRange;
	extern unsigned short QEP_ON;

	/* configure GPIO all in for startup safety -- this is ans should be default power-up, just to make sure again */
	i = 0x0000; WR_GPIO (GPIO_Dir_0, &i, 1);

	for(;;){	/* forever !!! */

		/* Sate Machines heartbeat... */
		if (state.BLK_count >= state.BLK_Ncount){
			state.BLK_count=0L;
			++state.DSP_time;
			if (++state.DSP_tens == 10){
				state.mode ^= 1;
				state.DSP_tens = 0;
			}
		}

		/* state change request? */
		if (state.set_mode){
				state.mode |= state.set_mode;
				state.set_mode = 0;
		}
		if (state.clr_mode){
				state.mode &= ~state.clr_mode;
				state.clr_mode = 0;
		}

		
	} /* repeat idle loop forever... */
}
