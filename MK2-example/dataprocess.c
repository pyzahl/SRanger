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
/* 20040820 CVS fix2 */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

/*
 *
 *	dataprocess.c
 *
 *	This is the ISR of the DMA. This ISR is called at each new sample.
 */


/* ============================================================
    ** Recorder / Scope functionality **
    from Alex:
    I made the record function for SR2. The execution time depends on the buffers position. 
    For instance, if both buffers are in the SDRAM, it means 44 DSP cycles by write in SDRAM 
    plus the overhead (23 DSP cycles): 88+23=111 cycles.
 
    Here is the definition that you have to add in your C file:
 
   Definition of the record signal function defined in the assembler file
   This function records in Signal1() and Signal2() if blcklen is not equal to -1
   pSignal1 and pSignal2 pointers are used to determine the recorded signals
  ==============================================================
 */


// Definition of the record signal functions defined in the assembler file
// This functions record in Signalx if blcklen16/32 is not equal to -1
// pSignal1 and pSignal2 pointers are used to determine the recorded signals
 
extern void RecSignalsASM16();
extern void RecSignalsASM32();
 

#include "main_dataexchange.h"
#include "dataprocess.h"  
#include "mul32.h"

/* local used variables for automatic offset compensation */
long    memb[8];        /* 32 bit variable used to calculate the input0 offset*/
int     blcklen;	/* Block length, used for the offset measurement*/
int     IdleTimeTmp;
long    tmpsum;

// RMS buffer
#define RMS_N2           8
#define RMS_N            (1 << RMS_N2)
int     rms_pipi = 0;       /* Pipe index */
int     rms_I_pipe[RMS_N] = 
{ 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0
};
long    rms_I2_pipe[RMS_N] = 
{ 
	0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 
	0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 
	0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 
	0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0L,  0L,0L,0L,0L, 0L,0L,0L,0
};

// 8x digital sigma-delta over sampling using bit0 of 16 -> gain of 2 bits resoultion (16+2=18)
#define SIGMA_DELTA_LEN   8
int     sigma_delta_index = 0;
long    zpos_xymult = 0L;
long    s_xymult = 0L;
long    s_xymult_prev = 0L;
long    d_tmp=0L;
int     tmp_hrbits = 0;

//#define SIGMA_DELTA_HR_MAKS_FAST
#ifdef SIGMA_DELTA_HR_MAKS_FAST  // Fast HR Matrix -- good idea, but performance/distorsion issues with the A810 due to the high dynamic demands
int     sigma_delta_hr_mask[SIGMA_DELTA_LEN * SIGMA_DELTA_LEN] = { 
	0, 0, 0, 0,  0, 0, 0, 0,
	0, 0, 0, 0,  1, 0, 0, 0,
	0, 0, 0, 1,  0, 0, 0, 1,
	0, 0, 1, 0,  0, 1, 0, 1,

	0, 1, 0, 1,  0, 1, 0, 1,
	0, 1, 1, 0,  1, 1, 0, 1,
	1, 0, 1, 1,  1, 0, 1, 1,
	1, 1, 1, 1,  0, 1, 1, 1
};
#else // Slow HR Matrix -- actually better analog performance
int     sigma_delta_hr_mask[SIGMA_DELTA_LEN * SIGMA_DELTA_LEN] = { 
	0, 0, 0, 0,  0, 0, 0, 0,
	1, 0, 0, 0,  0, 0, 0, 0,
	1, 1, 0, 0,  0, 0, 0, 0,
	1, 1, 1, 0,  0, 0, 0, 0,

	1, 1, 1, 1,  0, 0, 0, 0,
	1, 1, 1, 1,  1, 0, 0, 0,
	1, 1, 1, 1,  1, 1, 0, 0,
	1, 1, 1, 1,  1, 1, 1, 0
};
#endif

// for(hrb=0; hrb<8; ++hrb) {for(i=0; i<8; ++i) printf ("%d, ", hrb>i?1:0 ); printf("\n");

#define HR_OUT(CH, VALUE32) tmp_hrbits = _lsshl (VALUE32, -13) & 7; AIC_OUT(CH) = _sadd (_lsshl (VALUE32, -16), sigma_delta_hr_mask[(tmp_hrbits<<3) + sigma_delta_index])



int     sdt=0;
int     sdt_16=0;

unsigned short  QEP_cnt_old[2];
unsigned long   SUM_QEP_cnt_Diff[2];
long   DSP_time;

int     gate_cnt = 0;
int     gate_cnt_multiplier = 0;
int     gate_cnt_1 = 0;
int     feedback_hold = 0; /* Probe controlled Feedback-Hold flag */
int     pipi = 0;       /* Pipe index */
int     scnt = 0;       /* Slow summing count */
int     mout6_bias   = 0; /* Holds original bias value, while mout6 gets offset adjusted */
int     mout_orig[3] = {0,0,0}; /* Holds original value, while mout0..2 gets offset adjusted */

/* IIR tmp */

long   Q30L   = 1073741823L;
long   Q15L   = 32767L;
int    Q15    = 32767;
int    AbsIn  = 0;

/* RANDOM GEN */

long randomnum = 1L;


/* externals of SPM control */

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern CR_OUT_PULSE     CR_out_pulse;
extern CR_GENERIC_IO    CR_generic_io;
extern RECORDER         recorder;

extern struct aicregdef    aicreg;


long xy_vec[4];
long mm_vec[4];
long result_vec[4];


/* Auxillary Random Number Generator */

#define RNG_a 16807         /* multiplier */
#define RNG_m 2147483647L   /* 2**31 - 1 */
#define RNG_q 127773L       /* m div a */
#define RNG_r 2836          /* m mod a */

inline void generate_nextlongrand (){
      unsigned long lo, hi;

      lo = _lsmpy (RNG_a, randomnum & 0xFFFF);
      hi = _lsmpy (RNG_a, (unsigned long)randomnum >> 16);
      lo += (hi & 0x7FFF) << 16;
      if (lo > RNG_m){
            lo &= RNG_m;
            ++lo;
      }
      lo += hi >> 15;
      if (lo > RNG_m){
            lo &= RNG_m;
            ++lo;
      }
      randomnum = (long)lo;
}


/* This is ISR is called on each new sample.  The "mode"/statevariable
 * should be initialized with AIC_OFFSET_COMPENSATION before starting
 * the AIC/DMA isr, this assures the correct offset initialization and
 * runs the automatic offset compensation on startup.
 */


interrupt void dataprocess()
{
	int i;
	asm_read_time ();

	/* Load DataTime */
	state.DataProcessTime = (int)DSP_time;

	/* Compute IdleTime */
	IdleTimeTmp   -= state.DataProcessTime;
	state.IdleTime = IdleTimeTmp;


	if (sigma_delta_index & 1){

#ifdef USE_ANALOG_16 // if special build for MK2-Analog_16
		analog.counter[0] = 0L; // Counter/Timer support not yet available via FPGA
		analog.counter[1] = 0L; // Counter/Timer support not yet available via FPGA

#else // default: MK2-A810

		/* Automatic Aligned Gateing by scan or probe process */
		asm_counter_accumulate (); /* accumulate events in counters */
			
		/* always handle Counter_1 -- 16it gatetime only (fast only, < 800ms @ 75 kHz) */
		if (++gate_cnt_1 >= CR_generic_io.gatetime_1){
			gate_cnt_1 = 0;
			CR_generic_io.count_1 = analog.counter[1];
			analog.counter[1] = 0L;
				
			if (CR_generic_io.count_1 > CR_generic_io.peak_count_1) 
				CR_generic_io.peak_count_1 = CR_generic_io.count_1;
		}
	
		/* stand alone Rate Meter Mode else gating managed via spm_areascan or _probe module */
				
		/* handle Counter_0 -- 32it gatetime (very wide range) */
		if (gate_cnt_multiplier >= CR_generic_io.gatetime_h_0){
			if (++gate_cnt >= CR_generic_io.gatetime_l_0){
				gate_cnt = 0;
				gate_cnt_multiplier = 0;
						
				CR_generic_io.count_0 = analog.counter[0];
				analog.counter[0] = 0L;
						
				if (CR_generic_io.count_0 > CR_generic_io.peak_count_0) 
					CR_generic_io.peak_count_0 = CR_generic_io.count_0;
			}
		} else { // this makes up a 32bit counter...
			if (++gate_cnt == 0)
				++gate_cnt_multiplier;
		}
#endif		
	}


#if 0
	// Average and RMS computations
	feedback.I_avg = _lsadd (feedback.I_avg, AIC_IN(0));
	feedback.I_avg = _lssub (feedback.I_avg, rms_I_pipe[rms_pipi]);
	rms_I_pipe[rms_pipi] = AIC_IN(0);
	
	tmpsum = _lssub (AIC_IN(0), _lsshl (feedback.I_avg, -RMS_N2));
	tmpsum = _abss(tmpsum);
	if (tmpsum > 2047) // need to limit to avoid overflow of sum
	        tmpsum = 2047;
	tmpsum *= tmpsum;
	feedback.I_rms = _lsadd (feedback.I_rms, tmpsum);
	feedback.I_rms = _lssub (feedback.I_rms, rms_I2_pipe[rms_pipi]);
	rms_I2_pipe[rms_pipi]  = tmpsum;
	
	if (++rms_pipi == RMS_N) 
	        rms_pipi = 0;

	/* "virtual" DSP based differential input for IN0 and IN4 as reference remapped on IN0 */
			
	if (state.mode & MD_DIFFIN0M4){
		AIC_IN(0) = _ssub (AIC_IN(0), AIC_IN(4));
	}
#endif
	

	// feedback.I_fbw = AIC_IN(0);
	// AbsIn = _abss(AIC_IN(0));
        // HR_OUT (0, move.xyz_vec[i_X]); // HR processing of > 16bit...
        sigma_delta_index = (++sigma_delta_index) & 7;


	// simply map data in and out
	for (i=0; i<8; ++i){
	   AIC_OUT(i)   = analog.out[i];
	   analog.in[i] = AIC_IN(i);
	}
	analog.dsptime = DSP_time;

#if 0
// Auxillary outputs, option, coarse moves overrides, etc.

	if (state.mode & MD_NOISE){
		generate_nextlongrand ();
		AIC_OUT(6) = _lsshl (_smac (probe.Upos, randomnum, probe.AC_amp), -16);
	}
#endif
	
	/* hooks to universal recorder */
	if (recorder.pflg){
		switch (recorder.pflg){
		case 1: RecSignalsASM16(); break;
		case 2: RecSignalsASM32(); break;
		}
	}

	
	/* increment DSP blink statemaschine's counter and time reference */
	++state.BLK_count;

	/* -- end of all data processing, preformance statistics update now -- */
	
	asm_read_time ();

	/* Load IdleTime */
	IdleTimeTmp = (int)DSP_time;

	/* Compute DataTime */
	state.DataProcessTime -= IdleTimeTmp;


	/* Load Peak Detection */
	if (abs(state.DataProcessTime) > abs(state.DataProcessTime_Peak)){
		 state.DataProcessTime_Peak = state.DataProcessTime;
		 state.IdleTime_Peak = state.IdleTime;
	}
}



