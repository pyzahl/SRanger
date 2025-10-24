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

/*
 * code derived of the PCI32 TMS320C32 DSP code "xsm.c, ..." and the SRanger FB_Demo.c
 * 20030107-PZ: start of porting
 * CVS FLICK2
 */
                 
#include "main_dataexchange.h"   
#include "main.h"  
#include "dataprocess.h"
#include "main_statemaschine.h"

/*
 * SPM subsystem
 * ==================================================
 * This structures are read/write accessed by Gxsm
 * for SPM control. 
 * (all define via #include "FB_spm_dataexchange.h")
 */


// IMPORTANT:
// KEEP THIS LISTS COMPATIBLE WITH STRUCT DEFINITIONS !!!!!

/* Init SPM state maschine */
SPM_STATEMACHINE state = {
		0,0,  // set, clear_mode
		0,    // state.mode
		0,    // state.last
		0,    //	state.BLK_count  = 0;
		2000, //	state.BLK_Ncount = 2000;
		0,    //	state.DSP_time   = 0;
		0,    //	state.DSP_tens   = 0;
		0,    //	state.DataProcessTime = 0;
		0,    //	state.IdleTime   = 0;
		0, 0, //        2x-dito .._peak
		0     //	state.DataProcessMode
};

/* A810 Configuration -- may be altered and then A810 restarted via AIC_STO, START cycle */
/* A810_CONFIG      a810_config = { 5, 1, 1 }; // 150kHz, +/-5V, QEP=on -- for SD on, testing */
A810_CONFIG      a810_config = { 5, 0, 1 }; // 150kHz, +/-10V, QEP=on -- for SD on, testing
/* A810_CONFIG      a810_config = { 10, 0, 1 }; // 75kHz, +/-10V, QEP=on */


/* Init all simple DA out: U and other simple steady state DAC channels */
ANALOG_VALUES    analog = {
	0,0,0,0, 0,0,0,0,  // out 0..7
	0,0,0,0, 0,0,0,0, // in 0..7
	0L, // dsptime
	{ 0L,0L }, { 0L, 0L } // counters
};


DATA_SYNC_IO data_sync_io = {
	{0,0,0,0},
	{0,0,0,0},
	0,0,
	0,
	0,
	0 // pflg
};


CR_OUT_PULSE      CR_out_pulse = {
	0, // DSP_INT     start;           /* Initiate =WO */
	0, // DSP_INT     stop;            /* Cancel   =WO */
	10, // DSP_INT     duration;        /* Puls duration count =WR */
	100, // DSP_INT     period;          /* Puls period count =WR */
	1, //DSP_INT     number;          /* number of pulses =WR */
	0, //DSP_INT     on_bcode;        /* IO value at "on", while "duration" =WR */
	0, //DSP_INT     off_bcode;       /* IO value at "off", while remaining time of period =WR */
	0, //DSP_INT     reset_bcode;     /* IO value at end/cancel =WR */
	0, //DSP_INT     io_address;      /* IO address to use =WR */
	0, //DSP_INT     i_per;            /* on counter =RO */
	0, //DSP_INT     i_rep;           /* repeat counter =RO */
	0  //DSP_INT     pflg;            /* process active flag =RO */
};

CR_GENERIC_IO    CR_generic_io = {
	0, // DSP_INT     start;           /* Initiate =WO */
	0, // DSP_INT     stop;            /* Cancel   =WO */
	0, 0, // DSP_INT io port, io_rw 
	0, 0, // DSP_UINT io_data_lo, io_data_hi
	0, 0, 13L, // mode, gatetime, count
	999L, 888L, 0, 100L, // peak, peak_cur, xtime, peak_holdtime
	0  //DSP_INT     pflg;            /* process active flag =RO */
};

// recorder
extern long Signal1[];
extern long Signal2[];

RECORDER recorder = {
	(long)(&analog.in[0]), (long)(&analog.in[1]),
	-1L, -1L,
	0, 0
};
/* Signal Buffer for S1,S2, S1,S2 in SDRAM, 0x10000 word: 0x8000 */

void main()
{
#ifdef USE_ANALOG_16 // if special build for MK2-Analog_16
	/* Extern structure of AIC registers */
	extern struct aicreg_rec aic24reg;
#else // A810 config
	extern unsigned short FreqDiv;
	extern unsigned short ADCRange;
	extern unsigned short QEP_ON;
#endif


	/* fixed location of magic struct, reserved by SR Memlayout (Vis.Linker) */
	extern SPM_MAGIC_DATA_LOCATIONS magic;
	extern int     sigma_delta_hr_mask[];


	/* fill magic struct, contains version info and pointers to data structs */
	magic.magic        = 0x0000; /* not valid yet! */
	magic.version      = EXAMPLE_VERSION;
	magic.year         = EXAMPLE_DATE_YEAR;
	magic.mmdd         = EXAMPLE_DATE_MMDD;
	magic.dsp_soft_id  = EXAMPLE_SOFT_ID;
	magic.statemachine = (DSP_UINT)(&state);
	magic.AIC_in       = (DSP_UINT)(&AIC_IN(0));
	magic.AIC_out      = (DSP_UINT)(&AIC_OUT(0));
	magic.AIC_reg      = (DSP_UINT)(NULL);
	magic.feedback     = (DSP_UINT)(NULL);
	magic.analog       = (DSP_UINT)(&analog);
	magic.scan         = (DSP_UINT)(NULL);
	magic.move         = (DSP_UINT)(NULL);
	magic.probe        = (DSP_UINT)(NULL);
	magic.autoapproach = (DSP_UINT)(NULL);
	magic.datafifo     = (DSP_UINT)(NULL);
	magic.probedatafifo= (DSP_UINT)(NULL);
	magic.data_sync_io  =(DSP_UINT)(&data_sync_io);
	magic.feedback_mixer = (DSP_UINT)(NULL);
	magic.CR_out_puls  = (DSP_UINT)(&CR_out_pulse);
	magic.external     = (DSP_UINT)(NULL);
	magic.CR_generic_io= (DSP_UINT)(&CR_generic_io);
	magic.a810_config  = (DSP_UINT)(&a810_config);
#ifdef WATCH_ENABLE
	magic.watch        = (DSP_UINT)(&watch);
#else
	magic.watch        = 0x0000;
#endif
        magic.hr_mask      = (DSP_UINT)(&sigma_delta_hr_mask);
        magic.recorder     = (DSP_UINT)(&recorder);
 	magic.dummy1       = 0x0000;   /* Null Termination */
 	magic.dummy2       = 0xBBAA;   /* Null Termination */
 	magic.dummyl       = 0x44332211; /* Byte Order Test Indicator LONG */


	/* Acknowledge the PC */

	*(ioport int *) HPIC = Acknowledge;

	/* Init AIC registers : Defaut cfg (all gains = 0 db, except marked) */
	
// all AIC: running at 25475.54 Hz, anti-aliasing filter ON-FIR, x128 oversampling
//          VBias 1.35V, differential inputs, all input/output gains at 0dB

	/* Setup DSP timer/clock */

	asm_init_clock ();


#ifdef USE_ANALOG_16 // if special build for MK2-Analog_16

/* AIC24:

For the AIC loop delay, I suggest to set the anti-aliasing filter to
IIR (see attached document fopr loopback response). Then, the loop
delay will be 16 samples instead of 42 samples (for the FIR case). To
set the AIC24 with the IIR filter, set the 

AICReg(192) to AICReg(207) wtih 0x2721 instead of 0x2701. 

This way, all AIC will be set with a IIR filter. With the AIC24, the
anti-aliasing filter can't be removed on one input only but the FIR or
IIR set-up can be adjusted separately on each AIC.

*/


// all AIC: running at 25475.54 Hz, anti-aliasing filter ON-FIR, x128 oversampling
//          VBias 1.35V, differential inputs, all input/output gains at 0dB
        aic24reg.pReg4_m[0]=0x8780;
        aic24reg.pReg4_m[1]=0x8780;
        aic24reg.pReg4_m[2]=0x8780;
        aic24reg.pReg4_m[3]=0x8780;
        aic24reg.pReg4_m[4]=0x8780;
        aic24reg.pReg4_m[5]=0x8780;
        aic24reg.pReg4_m[6]=0x8780;
        aic24reg.pReg4_m[7]=0x8780;
        aic24reg.pReg4_m[8]=0x8780;
        aic24reg.pReg4_m[9]=0x8780;
        aic24reg.pReg4_m[10]=0x8780;
        aic24reg.pReg4_m[11]=0x8780;
        aic24reg.pReg4_m[12]=0x8780;
        aic24reg.pReg4_m[13]=0x8780;
        aic24reg.pReg4_m[14]=0x8780;
        aic24reg.pReg4_m[15]=0x8780;
        aic24reg.pReg4_n[0]=0x8700;
        aic24reg.pReg4_n[1]=0x8700;
        aic24reg.pReg4_n[2]=0x8700;
        aic24reg.pReg4_n[3]=0x8700;
        aic24reg.pReg4_n[4]=0x8700;
        aic24reg.pReg4_n[5]=0x8700;
        aic24reg.pReg4_n[6]=0x8700;
        aic24reg.pReg4_n[7]=0x8700;
        aic24reg.pReg4_n[8]=0x8700;
        aic24reg.pReg4_n[9]=0x8700;
        aic24reg.pReg4_n[10]=0x8700;
        aic24reg.pReg4_n[11]=0x8700;
        aic24reg.pReg4_n[12]=0x8700;
        aic24reg.pReg4_n[13]=0x8700;
        aic24reg.pReg4_n[14]=0x8700;
        aic24reg.pReg4_n[15]=0x8700;
        aic24reg.Reg3A[0]=0x6701;
        aic24reg.Reg3A[1]=0x6701;
        aic24reg.Reg3A[2]=0x6701;
        aic24reg.Reg3A[3]=0x6701;
        aic24reg.Reg3A[4]=0x6701;
        aic24reg.Reg3A[5]=0x6701;
        aic24reg.Reg3A[6]=0x6701;
        aic24reg.Reg3A[7]=0x6701;
        aic24reg.Reg3A[8]=0x6701;
        aic24reg.Reg3A[9]=0x6701;
        aic24reg.Reg3A[10]=0x6701;
        aic24reg.Reg3A[11]=0x6701;
        aic24reg.Reg3A[12]=0x6701;
        aic24reg.Reg3A[13]=0x6701;
        aic24reg.Reg3A[14]=0x6701;
        aic24reg.Reg3A[15]=0x6701;
        aic24reg.Reg3B[0]=0x6743;
        aic24reg.Reg3B[1]=0x6743;
        aic24reg.Reg3B[2]=0x6743;
        aic24reg.Reg3B[3]=0x6743;
        aic24reg.Reg3B[4]=0x6743;
        aic24reg.Reg3B[5]=0x6743;
        aic24reg.Reg3B[6]=0x6743;
        aic24reg.Reg3B[7]=0x6743;
        aic24reg.Reg3B[8]=0x6743;
        aic24reg.Reg3B[9]=0x6743;
        aic24reg.Reg3B[10]=0x6743;
        aic24reg.Reg3B[11]=0x6743;
        aic24reg.Reg3B[12]=0x6743;
        aic24reg.Reg3B[13]=0x6743;
        aic24reg.Reg3B[14]=0x6743;
        aic24reg.Reg3B[15]=0x6743;
        aic24reg.Reg3C[0]=0x6780;
        aic24reg.Reg3C[1]=0x6780;
        aic24reg.Reg3C[2]=0x6780;
        aic24reg.Reg3C[3]=0x6780;
        aic24reg.Reg3C[4]=0x6780;
        aic24reg.Reg3C[5]=0x6780;
        aic24reg.Reg3C[6]=0x6780;
        aic24reg.Reg3C[7]=0x6780;
        aic24reg.Reg3C[8]=0x6780;
        aic24reg.Reg3C[9]=0x6780;
        aic24reg.Reg3C[10]=0x6780;
        aic24reg.Reg3C[11]=0x6780;
        aic24reg.Reg3C[12]=0x6780;
        aic24reg.Reg3C[13]=0x6780;
        aic24reg.Reg3C[14]=0x6780;
        aic24reg.Reg3C[15]=0x6780;
        aic24reg.Reg4_m[0]=0x8797;
        aic24reg.Reg4_m[1]=0x8797;
        aic24reg.Reg4_m[2]=0x8797;
        aic24reg.Reg4_m[3]=0x8797;
        aic24reg.Reg4_m[4]=0x8797;
        aic24reg.Reg4_m[5]=0x8797;
        aic24reg.Reg4_m[6]=0x8797;
        aic24reg.Reg4_m[7]=0x8797;
        aic24reg.Reg4_m[8]=0x8797;
        aic24reg.Reg4_m[9]=0x8797;
        aic24reg.Reg4_m[10]=0x8797;
        aic24reg.Reg4_m[11]=0x8797;
        aic24reg.Reg4_m[12]=0x8797;
        aic24reg.Reg4_m[13]=0x8797;
        aic24reg.Reg4_m[14]=0x8797;
        aic24reg.Reg4_m[15]=0x8797;
        aic24reg.Reg4_n[0]=0x8708;
        aic24reg.Reg4_n[1]=0x8708;
        aic24reg.Reg4_n[2]=0x8708;
        aic24reg.Reg4_n[3]=0x8708;
        aic24reg.Reg4_n[4]=0x8708;
        aic24reg.Reg4_n[5]=0x8708;
        aic24reg.Reg4_n[6]=0x8708;
        aic24reg.Reg4_n[7]=0x8708;
        aic24reg.Reg4_n[8]=0x8708;
        aic24reg.Reg4_n[9]=0x8708;
        aic24reg.Reg4_n[10]=0x8708;
        aic24reg.Reg4_n[11]=0x8708;
        aic24reg.Reg4_n[12]=0x8708;
        aic24reg.Reg4_n[13]=0x8708;
        aic24reg.Reg4_n[14]=0x8708;
        aic24reg.Reg4_n[15]=0x8708;
        aic24reg.Reg5A[0]=0xA700;
        aic24reg.Reg5A[1]=0xA700;
        aic24reg.Reg5A[2]=0xA700;
        aic24reg.Reg5A[3]=0xA700;
        aic24reg.Reg5A[4]=0xA700;
        aic24reg.Reg5A[5]=0xA700;
        aic24reg.Reg5A[6]=0xA700;
        aic24reg.Reg5A[7]=0xA700;
        aic24reg.Reg5A[8]=0xA700;
        aic24reg.Reg5A[9]=0xA700;
        aic24reg.Reg5A[10]=0xA700;
        aic24reg.Reg5A[11]=0xA700;
        aic24reg.Reg5A[12]=0xA700;
        aic24reg.Reg5A[13]=0xA700;
        aic24reg.Reg5A[14]=0xA700;
        aic24reg.Reg5A[15]=0xA700;
        aic24reg.Reg5B[0]=0xA740;
        aic24reg.Reg5B[1]=0xA740;
        aic24reg.Reg5B[2]=0xA740;
        aic24reg.Reg5B[3]=0xA740;
        aic24reg.Reg5B[4]=0xA740;
        aic24reg.Reg5B[5]=0xA740;
        aic24reg.Reg5B[6]=0xA740;
        aic24reg.Reg5B[7]=0xA740;
        aic24reg.Reg5B[8]=0xA740;
        aic24reg.Reg5B[9]=0xA740;
        aic24reg.Reg5B[10]=0xA740;
        aic24reg.Reg5B[11]=0xA740;
        aic24reg.Reg5B[12]=0xA740;
        aic24reg.Reg5B[13]=0xA740;
        aic24reg.Reg5B[14]=0xA740;
        aic24reg.Reg5B[15]=0xA740;
        aic24reg.Reg5C[0]=0xA7BF;
        aic24reg.Reg5C[1]=0xA7BF;
        aic24reg.Reg5C[2]=0xA7BF;
        aic24reg.Reg5C[3]=0xA7BF;
        aic24reg.Reg5C[4]=0xA7BF;
        aic24reg.Reg5C[5]=0xA7BF;
        aic24reg.Reg5C[6]=0xA7BF;
        aic24reg.Reg5C[7]=0xA7BF;
        aic24reg.Reg5C[8]=0xA7BF;
        aic24reg.Reg5C[9]=0xA7BF;
        aic24reg.Reg5C[10]=0xA7BF;
        aic24reg.Reg5C[11]=0xA7BF;
        aic24reg.Reg5C[12]=0xA7BF;
        aic24reg.Reg5C[13]=0xA7BF;
        aic24reg.Reg5C[14]=0xA7BF;
        aic24reg.Reg5C[15]=0xA7BF;
        aic24reg.Reg6A[0]=0xC702;
        aic24reg.Reg6A[1]=0xC701;
        aic24reg.Reg6A[2]=0xC702;
        aic24reg.Reg6A[3]=0xC701;
        aic24reg.Reg6A[4]=0xC702;
        aic24reg.Reg6A[5]=0xC701;
        aic24reg.Reg6A[6]=0xC702;
        aic24reg.Reg6A[7]=0xC701;
        aic24reg.Reg6A[8]=0xC702;
        aic24reg.Reg6A[9]=0xC701;
        aic24reg.Reg6A[10]=0xC702;
        aic24reg.Reg6A[11]=0xC701;
        aic24reg.Reg6A[12]=0xC702;
        aic24reg.Reg6A[13]=0xC701;
        aic24reg.Reg6A[14]=0xC702;
        aic24reg.Reg6A[15]=0xC701;
        aic24reg.Reg6B[0]=0xC782;
        aic24reg.Reg6B[1]=0xC781;
        aic24reg.Reg6B[2]=0xC782;
        aic24reg.Reg6B[3]=0xC781;
        aic24reg.Reg6B[4]=0xC782;
        aic24reg.Reg6B[5]=0xC781;
        aic24reg.Reg6B[6]=0xC782;
        aic24reg.Reg6B[7]=0xC781;
        aic24reg.Reg6B[8]=0xC782;
        aic24reg.Reg6B[9]=0xC781;
        aic24reg.Reg6B[10]=0xC782;
        aic24reg.Reg6B[11]=0xC781;
        aic24reg.Reg6B[12]=0xC782;
        aic24reg.Reg6B[13]=0xC781;
        aic24reg.Reg6B[14]=0xC782;
        aic24reg.Reg6B[15]=0xC781;
        aic24reg.Reg1[0]=0x2721; // 0x2701 FIR (42x), 0x2721 IIR (16x)
        aic24reg.Reg1[1]=0x2721; // ..
        aic24reg.Reg1[2]=0x2721;
        aic24reg.Reg1[3]=0x2721;
        aic24reg.Reg1[4]=0x2721;
        aic24reg.Reg1[5]=0x2721;
        aic24reg.Reg1[6]=0x2721;
        aic24reg.Reg1[7]=0x2721;
        aic24reg.Reg1[8]=0x2721;
        aic24reg.Reg1[9]=0x2721;
        aic24reg.Reg1[10]=0x2721;
        aic24reg.Reg1[11]=0x2721;
        aic24reg.Reg1[12]=0x2721;
        aic24reg.Reg1[13]=0x2721;
        aic24reg.Reg1[14]=0x2721; // ..
        aic24reg.Reg1[15]=0x2721; // FIR/IIR
        aic24reg.Reg2[0]=0x47A0;
        aic24reg.Reg2[1]=0x47A0;
        aic24reg.Reg2[2]=0x47A0;
        aic24reg.Reg2[3]=0x47A0;
        aic24reg.Reg2[4]=0x47A0;
        aic24reg.Reg2[5]=0x47A0;
        aic24reg.Reg2[6]=0x47A0;
        aic24reg.Reg2[7]=0x47A0;
        aic24reg.Reg2[8]=0x47A0;
        aic24reg.Reg2[9]=0x47A0;
        aic24reg.Reg2[10]=0x47A0;
        aic24reg.Reg2[11]=0x47A0;
        aic24reg.Reg2[12]=0x47A0;
        aic24reg.Reg2[13]=0x47A0;
        aic24reg.Reg2[14]=0x47A0;
        aic24reg.Reg2[15]=0x47A0;

	/* Init AIC */

	start_aic24 ();
//	stop_aic24 (); // Stop AICs now again -- testing only

#else // default: MK2-A810

	/* Init Analog810 */

	FreqDiv   = a810_config.freq_div;     // [default: =10 75kHz *** 5 ... 65536  150kHz at N=5   Fs = Clk_in/(N * 200), Clk_in=150MHz] / 2!!!!
	ADCRange  = a810_config.adc_range;    // default: =0 0: +/-10V, 1:+/-5V
	QEP_ON    = a810_config.qep_on;       // default: =1 (on) manage QEP counters

	start_Analog810 ();
//	stop_Analog810 (); // Stop AICs now again -- testing only

#endif

	/*
	 * Wait for DMA interrupt (see dataprocess.c for interrupt service routine)
	 * while running the never ending state maschine's idle and control loop.
	 */

	magic.magic        = EXAMPLE_MAGIC; /* now valid! */

	/* Start State Maschine now */

	dsp_idle_loop ();
}

