/* SRanger DSP C code
 *
 * A Dolby (Digital) Pro-Logic (Thx) emulation and demonstration
 * for the Signal Ranger SP2 DSP board
 * Additional Sound Field processing options and more...
 *
 * Copyright (C) 2003 Percy Zahl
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

#include "FB_driver.h"                    
#include "FB_thx.h"  
#include "dataprocess.h"
#include "FB_thx_dataexchange.h"

/*
 * Sound Field Processing
 * ==================================================
 * (all define via #include "FB_thx_dataexchange.h")
 */

// initializing of global structs in this way saves a lot of space!!

/* Init SPM state maschine */
STATEMACHINE state = {
                0,0,  // set, clear_mode
                MD_BUSY,    //   state.mode       = MD_BUSY;
                MD_PROCESS | MD_OFFSETCOMP, // state.last_mode  = MD_READY | MD_PID | MD_OFFSETCOMP;
                0,    //        state.BLK_count  = 0;
                2000, //        state.BLK_Ncount = 2000;
                0,    //        state.DSP_time   = 0;
                0,    //        state.DSP_tens   = 0;
                0,    //        state.DataProcessTime = 0;
                0,    //        state.IdleTime   = 0;
                AIC_OFFSET_COMPENSATION    //   state.DataProcessMode = AIC_OFFSET_COMPENSATION;
};



#define DL DELAYLINE_LENGTH

/* FIR PARAMETER -- Surround Channel */
FIR_PARAMETER fir_surround = {
		DL-0,   DL-438,   DL-779,   DL-856,   DL-910,  DL-1538,  DL-1751, // tap delay
	       0,    32767,    20000,         0,        0,        0,        0  // tap gain
};

/* FIR PARAMETER -- Surround Channel */
FIR_PARAMETER fir_right = {
		DL-0,   DL-438,   DL-779,   DL-856,   DL-1500,  DL-1838,  DL-2020, // tap delay
	    2000,     4000,     3000,     1700,       800,      100,       30  // tap gain
};

/* FIR PARAMETER -- Surround Channel */
FIR_PARAMETER fir_left = {
		DL-0,   DL-438,   DL-779,   DL-856,    DL-910,  DL-1538,  DL-1751, // tap delay
	    2000,     4000,     3000,     1700,       800,      100,       30  // tap gain
};

/* FIR PARAMETER -- used for peak monitoring */
FIR_PARAMETER surround_expander = {
		DL-1500,   DL-0,   DL-0,   DL-0,   DL-0,  DL-0,  DL-0, // tap delay
		1,        2,      3,      4,      5,     6,     7  // tap gain
};

/* FIR PARAMETER -- Center Channel FIR */
FIR_PARAMETER fir_center = {
		DL-0,   DL-438,   DL-779,   DL-856,   DL-910,  DL-1538,  DL-1751, // tap delay
	   32767,        0,        0,         0,        0,        0,        0  // tap gain
};

/* FIR PARAMETER -- Dynamic Compensation Parameters */
FIR_PARAMETER dyn_comp = { // Note: not used as FIR data
//      upper limit of surround_strength [1024...4096...] "ulss"
//              surround base amount [1024 == gain 1]
//                      bass avg len
		3600,    800,     14,   DL-0,   DL-0,  DL-0,  DL-0, // tap delay
	   -1000,   4700,  21300,      0,      0,     0,     0  // tap gain
//      out of phase correlation limit (-10 .. -5000)
//              center gain - 1024 (zero surround)  [1024...+ulss] "cg"
//                        dyn.expand gain
};

// in filter.asm
extern short surround_delayline [DELAYLINE_LENGTH];
extern short gain_buffer  [DELAYLINE_LENGTH];

extern short bass;
extern int dec_i;

typedef struct { unsigned short RdA, WrA, Num; } FLASH_CMD;

void main()
{
	/* Extern structure of AIC registers */
	extern	struct	iobufdef    iobuf;
	extern	struct aicregdef	aicreg;

	/* Test Scratch Mem in Ext Mem */
	FLASH_CMD *Flash = (FLASH_CMD*) 0x4990;
	short *FlashTest = (short*) 0x5000;
	int irw = 0;

	/* fixed location of magic struct, reserved by SR Memlayout (Vis.Linker) */
	MAGIC_DATA_LOCATIONS    *magic = (MAGIC_DATA_LOCATIONS*) FB_THX_MAGIC_ADR;

	/* fill magic struct, contains version info and pointers to data structs */
	magic->magic        = 0x0000; /* not valid yet! */
	magic->version      = FB_THX_VERSION;
	magic->year         = FB_THX_DATE_YEAR;
	magic->mmdd         = FB_THX_DATE_MMDD;
	magic->dsp_soft_id  = FB_THX_SOFT_ID;
	magic->statemachine = (unsigned int)(&state);
	magic->AIC_in       = (unsigned int)(&iobuf.min0);
	magic->AIC_out      = (unsigned int)(&iobuf.mout0);
	magic->AIC_reg      = (unsigned int)(&aicreg);
	magic->FIR_sur      = (unsigned int)(&fir_surround);
	magic->sur_exp      = (unsigned int)(&surround_expander);
	magic->FIR_center   = (unsigned int)(&fir_center);
	magic->dyn_comp     = (unsigned int)(&dyn_comp);
	magic->FIR_left     = (unsigned int)(&fir_left);
	magic->FIR_right    = (unsigned int)(&fir_right);
	magic->dummy        = 0; /* Null Termination */
	magic->magic        = FB_THX_MAGIC; /* now valid! */

/*
	for (dec_i=1; dec_i<8; dec_i++){
				bass = 10*dec_i;
				asm_decfir ();
	}
*/
	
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
	
	aicreg.reg40=0x6895; // 3db in /-12db out
	aicreg.reg41=0x4895;
	aicreg.reg42=0x2803;
	aicreg.reg43=0x0803;
	aicreg.reg44=0x6803;
	aicreg.reg45=0x4803; // -12db Surround
	aicreg.reg46=0x2802; // -30db Center
	aicreg.reg47=0x0803;
	
	/* Init Flash(Boot) Driver */
	FB_Init();

	Flash->RdA = 0x8000;
	Flash->WrA = 0;
	Flash->Num = 0x1000;
	FlashTest[0] = 0xabcd;

	/* Init AIC */

	start_aic ();
	
	/*
	 * Wait for DMA interrupt (see dataprocess.c for interrupt service routine)
	 * while running the never ending state maschine's idle and control loop.
	 */

//	FB_WritePrepare(0x8000, 0x100);
//	FB_Write (0x1315);
//	FB_SetAddress (0x8002);
//	FB_Write (0x1416);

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

			/* Flash Data Move Job? */
			if (Flash->RdA >= 0x4000){
					if (Flash->Num-- > 0)
							FlashTest [irw++] = FB_Read (Flash->RdA++);
					else {
							Flash->RdA = 0; irw = 0;
					}
			}
	}
}

