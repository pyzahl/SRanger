/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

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

/*
 *
 *	rtengine.c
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
extern void RecDecRecorderASM32();
 
#include "main_dataexchange.h"
#include "rtengine.h"  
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

DSP_UINT   recorder_decc = 0; // decimation count
DSP_INT    recorder_dec_buffer[4][0x100] = {{
        //   16       32                 64                                   128                                                                        256
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0 },{
        //   16       32                 64                                   128                                                                        256
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0 },{
        //   16       32                 64                                   128                                                                        256
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0 },{
        //   16       32                 64                                   128                                                                        256
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 
	0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0,  0,0,0,0, 0,0,0,0 }
};


int     sdt=0;
int     sdt_16=0;

#ifdef USE_ANALOG_16 
int  QEP_cnt[2];
#endif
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

/* externals of SPM control */

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern WAVEGEN          wavegen;
extern SERVO            m_servo;
extern SERVO            z_servo;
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

#define _SMAC    _smac
#define _SADD32  _lsadd
#define _SADD16  _sadd
#define _SSUB32  _lssub
#define _SAT32   _lsat
#define _SMPY32  _lsmpy

// for(hrb=0; hrb<8; ++hrb) {for(i=0; i<8; ++i) printf ("%d, ", hrb>i?1:0 ); printf("\n");
#define HR_OUT(CH, VALUE32) tmp_hrbits = _lsshl (VALUE32, -13) & 7; AIC_OUT(CH) = _sadd (_lsshl (VALUE32, -16), sigma_delta_hr_mask[(tmp_hrbits<<3) + sigma_delta_index])
#define DC_OUT(CH, VALUE32) AIC_OUT(CH) = _sshl (VALUE32, -16)

inline void run_servo_timestep (SERVO *servo){
	long long tmp;
	servo->i_sum = _SAT32 ((long)servo->i_sum + (long)( ((long long)servo->delta * (long long)servo->ci) >> (15+23)) );
	tmp = (long)((long)servo->i_sum + (((long long)servo->delta * (long long) servo->cp) >> (15+23)));
	// make both output polarities available
	servo->control = _SAT32 (tmp);
	servo->neg_control = _SAT32 (-tmp);
	servo->watch = 1;
}


/* generic analog out mixer used for most channels */
inline void compute_analog_out (int ch, OUT_MIXER *out){
	// sub or smac B operation
	if (out->smac_b_fac_q15_p != NULL){
		out->s = *(out->p);
		out->s = _SMAC (out->s, *(out->sub_b_p),*(out->smac_b_fac_q15_p));
	} else {
		out->s = _SSUB32 (*(out->p), *(out->sub_b_p)); 
	}

	// add or smac A operation
	if (out->smac_a_fac_q15_p != NULL){
		out->s = _SMAC (out->s, *(out->add_a_p),*(out->smac_a_fac_q15_p));
	} else {
		out->s = _SADD32 (out->s, *(out->add_a_p)); 
	}
	// HR output
	HR_OUT (ch, out->s);
}

/* simple out mixer for coarse mode wave output to channel mixing -- 16bit aligned for wave !! */
inline void compute_analog_wave_out (int ch, OUT_MIXER *out){
	out->s = _SADD16 (*(out->add_a_p), *(out->p));
	AIC_OUT(ch) = out->s;
}


// Data Processing Tasks  dp_task_001..008(void)
//===========================================================
// scheduled in data process
// executed in idle loop with 01 = highest priority down to 08

int dp_task_001(void){
	int i;
// ============================================================
// PROCESS MODULE: ANALOG_IN
// ============================================================
	// copy AD inputs -- scale to 15.16
	for (i=0; i<8; ++i){
		analog.in[i] = ((long)AIC_IN(i)) << 16;
	}
	// any differentials?
	for (i=0; i<4; ++i){
		analog.in[i] = _SSUB32 (analog.in[i], *analog.diff_in_p[i]);
	}
        return 0;
}

int dp_task_002(void){
// ============================================================
// PROCESS MODULE: COUNTER
// ============================================================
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
        return 0;
}

int dp_task_003(void){
        RecSignalsASM16();
        return 0;
}

int dp_task_004(void){
        RecSignalsASM32();
        return 0;
}

// Recorder
int dp_task_005(void){
        int i;
        for (i=0; i<4; ++i){
                // decimating data ring buffer: recorder_decc is 8 bit uchar and thus loops at 255++ to 0
                recorder.dec_sum[i] -= recorder_dec_buffer[i][recorder_decc];
                recorder_dec_buffer[i][recorder_decc] = AIC_IN(i); // IN(i)
                recorder.dec_sum[i] += (DSP_INT32)AIC_IN(i);
        }
        // decimating data ring buffer: recorder_decc is 8 bit uchar and thus loops at 255++ to 0
        recorder_decc++;
        recorder_decc &= 0xff; // and why is UNIT8 not working here????
        if (recorder_decc==0){
                for (i=0; i<2; ++i){
                        recorder.dec_val[i] = recorder.dec_sum[i] >> 8;
                        recorder.ring_buffer[i][recorder.deci] = recorder.dec_val[i];
                }
                RecDecRecorderASM16(); // store to SDRAM buffers
                recorder.deci++;
                recorder.deci &= 0x0fff; // 0..4095
        }
        return 0;
}

int dp_task_006(void){
// ============================================================
// PROCESS MODULE: FULL BW: LockIn task
// ============================================================
        run_lockin ();
        return 0;
}

int dp_task_007(void){
        int i;
// ==================================================
// NO MORE TIME OR PHASE CRITICAL ANALOG OUTPUT
// ADJUSTMENTS PAST dp_task_006
// ==================================================

// PROCESS MODULE: ANALOG OUTPUT MIXER
// ==================================================

// simply process all output channels now in same manner
// ** max_out_ch is 8 for all, must be 7 to not override PAC/PLL output set to CH7 fixed if PLL processing is on.
	for (i=0; i<8; ++i)
		compute_analog_out (i, &analog.out[i]);

// ========== END OUTPUT ANALOG DATA [except coase mover signal overrides later] ==========

        sigma_delta_index = (++sigma_delta_index) & 7;

// ========== END HR processing ================
        return 0;
}

int dp_task_008(void){
        int i,k;

// PROCESS MODULE: WAVE and PULSE out OVERRIDES if active!!
// ======================================================================

	run_wavegen ();
	
	/* Run Autoapproch/Movercontrol task ? */
	for (i=0; i<wavegen.n_wave_channels; ++i){
	  k = wavegen.channel_mapping[i] & 7;

	  // wave output computation
	  compute_analog_wave_out (k, &analog.out[8+k]);
	}
        return 0;
}

// BiQuads
int dp_task_009(void){
        int i;
        long y;
        // analog.in_bq[8], in_x[2][8], in_y[2][8];
        // analog.in_bq_coef[5][8];
        // ** BiQuad Coefs [b0,b1,b2,-a1,-a2] in Q16 -- must negate a1, a2
        // **  "y[n] = b0 x[n] + b1 x[n − 1] + b2 x[n − 2] − a1 y[n − 1] − a2 y[n − 2]"
        // **-> y[n] = b0 x[n] + b1 x[n − 1] + b2 x[n − 2] +(−a1) y[n − 1] +(−a2) y[n − 2] 

        for (i=0; i<8; ++i){
                if (analog.in_bq_coef[0][i] == 0){
                        analog.in_y[0][i] = AIC_IN(i);
                        continue;
                }
                /*
                y = analog.in_bq_coef[0][i] * AIC_IN(i)          // x[n]
                  + analog.in_bq_coef[1][i] * analog.in_x[0][i]  // x[n-1]
                  + analog.in_bq_coef[2][i] * analog.in_x[1][i]  // x[n-2]
                  + analog.in_bq_coef[3][i] * analog.in_y[0][i]  // y[n-1]
                  + analog.in_bq_coef[4][i] * analog.in_y[1][i]; // y[n-2]
                y = _lsshl (y, -16);
                */
                
                // _smac (i32, i16, i16) -->  i32 = i32 + i16*i16
                y = 0;
                y = _smac(y, analog.in_bq_coef[0][i], AIC_IN(i));         // x[n]
                y = _smac(y, analog.in_bq_coef[1][i], analog.in_x[0][i]); // x[n-1]
                y = _smac(y, analog.in_bq_coef[2][i], analog.in_x[1][i]); // x[n-2]
                y = _smac(y, analog.in_bq_coef[3][i], analog.in_y[0][i]); // y[n-1]
                y =  _lsshl (_smac(y, analog.in_bq_coef[4][i], analog.in_y[1][i]), -16); // y[n-2]
                
                
                // update delay lines for next iteration:
                analog.in_x[1][i] = analog.in_x[0][i]; // x[n-2]
                analog.in_x[0][i] = AIC_IN(i); // x[n-1]

                analog.in_y[1][i] = analog.in_y[0][i]; // y[n-2]
                analog.in_y[0][i] = y ; // y[n-1]
        }
        
        return 0;
}

int dp_task_010(void){
// ============================================================
// PROCESS MODULE: MOTOR SERVO
// ============================================================

	m_servo.delta = _SAT32 ((long)m_servo.setpoint - (long)*m_servo.input); // Q23 input and setpoint, SAT difference
	run_servo_timestep (&m_servo);
        return 0;
}

int dp_task_011(void){
        return 0;
}

int dp_task_012(void){
        return 0;
}

typedef int (*func_ptr)(void);

func_ptr dp_task_list[NUM_DATA_PROCESSING_TASKS+1] = {
        NULL,
        dp_task_001, dp_task_002, dp_task_003, dp_task_004,
        dp_task_005, dp_task_006, dp_task_007, dp_task_008,
        dp_task_009, dp_task_010, dp_task_011, dp_task_012
};


/* This is ISR is called on each new sample.  The "mode"/statevariable
 * should be initialized with AIC_OFFSET_COMPENSATION before starting
 * the AIC/DMA isr, this assures the correct offset initialization and
 * runs the automatic offset compensation on startup.
 */

#if 0
interrupt void rtengine()
{
	++state.DSP_time; // 150kHz dataprocessing synchronous time ticks
}
#else
interrupt void rtengine()
{
        int i, ip;
        unsigned long tmp1, tmp2;
// ============================================================
// PROCESS MODULE: DSP PROCESSING CLOCK TICKS and TIME KEEPING
// ============================================================
        // now done via SR3PRO_A810Driver[-interruptible-no-kernel-int].lib
        //IER &= ~0x0010; // Disable INT4 (kernel) -- protect data integrity (atomic read/write protect not necessary for data manipulated inside here)

        TSCReadSecond();
        state.DataProcessReentryTime = MeasuredTime;
        tmp1 = state.DataProcessReentryPeak & 0xffff; // LO (min time)
        tmp2 = state.DataProcessReentryPeak >> 16;    // HI (max time)
        state.DataProcessReentryPeak  = tmp1 < MeasuredTime ?  tmp1 : MeasuredTime; // LO (min time)
        state.DataProcessReentryPeak |= (tmp2 > MeasuredTime ?  tmp2 : MeasuredTime) << 16; // HI (max time)
        
	TSCReadFirst(); // Reference time start now

        MeasuredTime -= state.DataProcessTime; // time outside dataprocess (but incl. little overhead DMA, ...)
        tmp1 = state.IdleTime_Peak & 0xffff; // LO (min time)
        tmp2 = state.IdleTime_Peak >> 16;    // HI (max time)
        state.IdleTime_Peak  = tmp1 < MeasuredTime ?  tmp1 : MeasuredTime; // LO (min time)
        state.IdleTime_Peak |= (tmp2 > MeasuredTime ?  tmp2 : MeasuredTime) << 16; // HI (max time)
        
	++state.DSP_time; // 150kHz dataprocessing synchronous time ticks

        // inspect and return ASAP on missed complete processing (Emergency: only if not aborted correctly in time)
        for (i=1; i<=NUM_DATA_PROCESSING_TASKS; i++)
                if (state.dp_task_control[i].process_flag&1)
                        state.dp_task_control[i].missed_count++; // inclrement missed count

        if (state.dp_task_control[0].process_flag&1){ // self running?
                state.dp_task_control[0].missed_count++; // increment missed (aborted) system call count
                return;  // abort now and return ASAP
        }
        

// ============================================================
// REAL TIME PROCESS CONTROL
// ============================================================

        /* Initialize active processes for this cycle 
           -- flag mask 0x10 for active always
           -- flag mask 0x20 for active on ODD only
           -- flag mask 0x40 for active on EVEN only
        */
        for (i=1; i<=NUM_DATA_PROCESSING_TASKS; i++){
                /*
                if (state.dp_task_control[i].process_flag & 0x10)
                        state.dp_task_control[i].process_flag |= 1;
                else if (state.dp_task_control[i].process_flag & 0x20 && state.DSP_time&1)
                        state.dp_task_control[i].process_flag |= 1;
                else if (state.dp_task_control[i].process_flag & 0x40 && !(state.DSP_time&1))
                        state.dp_task_control[i].process_flag |= 1;
                */
                // OR
                state.dp_task_control[i].process_flag |= 
                           (state.dp_task_control[i].process_flag & 0x10)
                        || (state.dp_task_control[i].process_flag & 0x20 && state.DSP_time&1)
                        || (state.dp_task_control[i].process_flag & 0x40 && !(state.DSP_time&1))
                        ? 1 : 0;
        }
        
        state.dp_task_control[0].process_flag |= 1; // set self to running now
	TSCReadSecond();
        state.dp_task_control[0].process_time = MeasuredTime;

        /* HI PRIORITY: Data Processing Tasks */
        ip=0;
        for (i=1; i<=NUM_DATA_PROCESSING_TASKS; i++){
                if (state.dp_task_control[i].process_flag&1){
                        dp_task_list [i] (); // Execute RT Task
                        TSCReadSecond ();
                        state.dp_task_control[i].process_time = MeasuredTime; // incremental!
                        tmp1 = state.dp_task_control[i].process_time_peak_now & 0xffff; // last peak of process time (LO)
                        tmp2 = MeasuredTime - state.dp_task_control[ip].process_time;  // actual process time from difference to previouly [ip] executed task
                        state.dp_task_control[i].process_time_peak_now  = tmp2 << 16;  // actual process time from difference -> upper 16 (HI)
                        state.dp_task_control[i].process_time_peak_now |= tmp2 > tmp1 ? tmp2 : tmp1; // peak in lower 16 (LO)
                        state.dp_task_control[i].process_flag &= 0xf0; // completed, remove flag bit 0
                        ip=i;
                }
                if (MeasuredTime > state.DP_max_time_until_abort) // time since start processing -- may selfadjust via 4000-max of next ???
                        break; // abort, running out of time! approx max 4500 - 100 - 60 - N x 120??? for possible McBSP interrupt -- ticks available to reentry
        }

        /* Update Dataprocess Time Total */
        TSCReadSecond();
        state.DataProcessTime = MeasuredTime;

        /* Total Processing System Time DP[0] and Peak */
        tmp1 = state.dp_task_control[0].process_time_peak_now & 0xffff;
        state.dp_task_control[0].process_time_peak_now  = MeasuredTime << 16; // actual total data process time -> upper 16 (HI)
        state.dp_task_control[0].process_time_peak_now |= MeasuredTime > tmp1 ? MeasuredTime : tmp1; // peak in lower 16 (LO)

        /* END of DP */
        state.dp_task_control[0].process_flag &= 0xf0; // self completed

        // now done via SR3PRO_A810Driver[-interruptible-no-kernel-int].lib
        //IER |= 0x0010; // Enable INT4 (kernel)  
}
#endif

