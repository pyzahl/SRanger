/* SRanger
 *
 * DSP tools for Linux
 * DSP part:  http://sranger.sf.net
 *
 * Copyright (C) 1999,2000,2001,2002 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home:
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

                    
#include "FB_sf.h"  
#include "dataprocess.h"
#include "FB_sf_dataexchange.h"

/*
 * Sound Field Processing
 * ==================================================
 * (all define via #include "FB_sf_dataexchange.h")
 */

// initializing of global structs in this way saves a lot of space!!

/* Init SPM state maschine */
STATEMACHINE state = {
                0,0,  // set, clear_mode
                MD_BUSY,    //   state.mode       = MD_BUSY;
                MD_PROCESS, // state.last_mode  = MD_READY | MD_PID | MD_OFFSETCOMP;
                0,    //        state.BLK_count  = 0;
                2000, //        state.BLK_Ncount = 2000;
                0,    //        state.DSP_time   = 0;
                0,    //        state.DSP_tens   = 0;
                0,    //        state.DataProcessTime = 0;
                0,    //        state.IdleTime   = 0;
                AIC_OFFSET_COMPENSATION    //   state.DataProcessMode = AIC_OFFSET_COMPENSATION;
};


#define DL DELAYLINE_LENGTH
// my first try -- not bad
// delay : DL-N
//		    0,    10,   100,   300,   900,  1400,  2000, // tap delay
//		32767, 32767, 20000, 15500, 18900,  5400,  6200  // tap gain

/* FIR PARAMETER -- Right-Front */
FIR_PARAMETER fir_rf = {
		DL-0,   DL-438,   DL-779,   DL-856,   DL-910,  DL-1538,  DL-1751, // tap delay
		32767, 32767, 26803, 20807, 23559,  8748,  7929  // tap gain
};

/* FIR PARAMETER -- Left-Front */
FIR_PARAMETER fir_lf = {
	    DL-0,   DL-438,   DL-779,   DL-856,   DL-910,  DL-1538,  DL-1751, // tap delay
		32767, 32767, 26803, 20807, 23559,  8748,  7929  // tap gain
};

/* FIR PARAMETER -- Right-Rear */
FIR_PARAMETER fir_rr = {
	    DL-0,   DL-300,   DL-600,   DL-888,   DL-960,  DL-1400,  DL-2000, // tap delay
		32767, 32767, 20000, 15500, 18900,  7400,  9200  // tap gain
};

/* FIR PARAMETER -- Left-Rear */
FIR_PARAMETER fir_lr = {
	    DL-0,   DL-300,   DL-600,   DL-888,   DL-960,  DL-1400,  DL-2000, // tap delay
		32767, 32767, 20000, 15500, 18900,  7400,  9200  // tap gain
};

// in filter.asm
extern short right_delayline [DELAYLINE_LENGTH];
extern short left_delayline  [DELAYLINE_LENGTH];



void main()
{
	/* Extern structure of AIC registers */
	extern	struct	iobufdef    iobuf;
	extern	struct aicregdef	aicreg;

	/* fixed location of magic struct, reserved by SR Memlayout (Vis.Linker) */
	MAGIC_DATA_LOCATIONS    *magic = (MAGIC_DATA_LOCATIONS*) FB_SF_MAGIC_ADR;

	/* fill magic struct, contains version info and pointers to data structs */
	magic->magic        = 0x0000; /* not valid yet! */
	magic->version      = FB_SF_VERSION;
	magic->year         = FB_SF_DATE_YEAR;
	magic->mmdd         = FB_SF_DATE_MMDD;
	magic->statemachine = (unsigned int)(&state);
	magic->AIC_in       = (unsigned int)(&iobuf.min0);
	magic->AIC_out      = (unsigned int)(&iobuf.mout0);
	magic->AIC_reg      = (unsigned int)(&aicreg);
	magic->FIR_rf       = (unsigned int)(&fir_rf);
	magic->FIR_lf       = (unsigned int)(&fir_lf);
	magic->FIR_rr       = (unsigned int)(&fir_rr);
	magic->FIR_lr       = (unsigned int)(&fir_lr);
//	magic->right_delayline = (unsigned int)(right_delayline);
//	magic->left_delayline  = (unsigned int)(left_delayline);
	magic->dummy        = 0; /* Null Termination */
	magic->magic        = FB_SF_MAGIC; /* now valid! */
	
	/* Init AIC registers : Defaut cfg (all gains = 0 db, except marked) */
	
	aicreg.valprd=0x08;
	
	aicreg.reg10=0x6250; /* AIC0 */
	aicreg.reg11=0x4250;
	aicreg.reg12=0x2250;
	aicreg.reg13=0x0250;
	aicreg.reg14=0x6250; /* AIC4 */
	aicreg.reg15=0x4250;
//	aicreg.reg15=0x4254; /* CtrlReg1, D2 enables FIR Bypass mode AIC5 */
	aicreg.reg16=0x2250;
	aicreg.reg17=0x0250;
//	aicreg.reg17=0x0254; /* CtrlReg1, D2 enables FIR Bypass mode AIC7 */
	
	aicreg.reg20=0x6401;
	aicreg.reg21=0x4401;
	aicreg.reg22=0x2401;
	aicreg.reg23=0x0401;
	aicreg.reg24=0x6401;
	aicreg.reg25=0x4401;
	aicreg.reg26=0x2401;
	aicreg.reg27=0x0401;
	
	aicreg.reg30=0x6601;
	aicreg.reg31=0x4601;
	aicreg.reg32=0x2601;
	aicreg.reg33=0x0601;
	aicreg.reg34=0x6601;
	aicreg.reg35=0x4601;
	aicreg.reg36=0x2601;
	aicreg.reg37=0x0601;
	
	aicreg.reg40=0x6800;
	aicreg.reg41=0x4800;
	aicreg.reg42=0x2800;
	aicreg.reg43=0x0800;
	aicreg.reg44=0x6800;
	aicreg.reg45=0x4800;
//	aicreg.reg45=0x48AA; /* Set Gain to +6dB */
	aicreg.reg46=0x2800;
	aicreg.reg47=0x0800;
//	aicreg.reg47=0x08AA;
		
	/* Init AIC */

	start_aic ();
	
	/*
	 * Wait for DMA interrupt (see dataprocess.c for interrupt service routine)
	 * while running the never ending state maschine's idle and control loop.
	 */

	for(;;){        /* forever !!! */
			
			/* Sate Machines heartbeat... */
			if (state.BLK_count >= state.BLK_Ncount){
					state.BLK_count=0L;
					++state.DSP_time;
					if (++state.DSP_tens == 10){
							state.mode ^= MD_BLK;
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
			
	}
}

