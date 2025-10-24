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

#include "dataprocess.h"  
#include "FB_spm_dataexchange.h"

/* local used variables for automatic offset compensation */
long    memb[8];        /* 32 bit variable used to calculate the input0 offset*/
int     blcklen;	/* Block length, used for the offset measurement*/
int     IdleTimeTmp;
long    tmpsum;

int     feedback_hold = 0; /* Probe controlled Feedback-Hold flag */
int     pipi = 0;       /* Pipe index */
int     scnt = 0;       /* Slow summing count */
int     mout6_bias   = 0; /* Holds original bias value, while mout6 gets offset adjusted */
int     mout_orig[3] = {0,0,0}; /* Holds original value, while mout0..2 gets offset adjusted */

/* externals of SPM control */

extern SPM_STATEMACHINE state;
extern SPM_PI_FEEDBACK  feedback;
extern EXT_CONTROL      external;
extern DFM_FUZZYMIX     dfm_fuzzymix;
extern ANALOG_VALUES    analog;
extern MOVE_OFFSET      move;
extern AREA_SCAN        scan;
extern AUTOAPPROACH     autoapp;
extern PROBE            probe;
extern CR_OUT_PULSE     CR_out_pulse;

extern int AS_ch2nd_constheight_enabled; /* const H mode flg of areascan process */
extern struct aicregdef    aicreg;

#define BIAS_ADJUST_STEP 4

/* smoothly adjust bias - make sure |analog_bias| < 32766-BIAS_ADJUST_STEP !!  */
inline void run_bias_adjust (){
	if (analog.bias-BIAS_ADJUST_STEP > AIC_OUT(6)){
		AIC_OUT(6) += BIAS_ADJUST_STEP;
	}else{	
		if (analog.bias+BIAS_ADJUST_STEP < AIC_OUT(6))
			AIC_OUT(6) -= BIAS_ADJUST_STEP;
		else	
			AIC_OUT(6) = analog.bias;
	}
}


/* This is ISR is called on each new sample.  The "mode"/statevariable
 * should be initialized with AIC_OFFSET_COMPENSATION before starting
 * the AIC/DMA isr, this assures the correct offset initialization and
 * runs the automatic offset compensation on startup.
 */

interrupt void dataprocess()
{
	/* Compute IdleTime */
//	IdleTimeTmp -= *(int*)TIM1;
//	state.IdleTime = IdleTimeTmp;

	/* Load DataTime */
//	state.DataProcessTime = *(int*)TIM1;

	/* To compensate FIR Filter OFF at AIC 5 and 7 */
//*	AIC_IN(5) =  _sshl(AIC_IN(5),1);
//*	AIC_IN(7) =  _sshl(AIC_IN(7),1);
	
	switch (state.DataProcessMode){

	case AIC_DATA_PROCESS_NORMAL:
		/* Update AIC_IN(0) and AIC_IN(1) with offset compensation ? */
		if (state.mode & MD_OFFSETCOMP){
			// AIC_IN(0) -= analog.offset[0]; //----> use SAT instructions:
			AIC_IN(0) = _ssub (AIC_IN(0), analog.offset[0]);
			AIC_IN(1) = _ssub (AIC_IN(1), analog.offset[1]);
			AIC_IN(2) = _ssub (AIC_IN(2), analog.offset[2]);
			AIC_IN(3) = _ssub (AIC_IN(3), analog.offset[3]);
			AIC_IN(4) = _ssub (AIC_IN(4), analog.offset[4]);
			AIC_IN(5) = _ssub (AIC_IN(5), analog.offset[5]);
			AIC_IN(6) = _ssub (AIC_IN(6), analog.offset[6]);
			AIC_IN(7) = _ssub (AIC_IN(7), analog.offset[7]);

			// restore Bias; without Offset Compensation now
			AIC_OUT(0) = mout_orig[0];
			AIC_OUT(1) = mout_orig[1];
			AIC_OUT(2) = mout_orig[2];
			AIC_OUT(6) = mout6_bias;
		}

		/* compute software differential input for AIC5 & AIC7 */
		if (state.mode & MD_AIC5M7){
			AIC_IN(5) = _ssub (AIC_IN(5), AIC_IN(7));
		}


		/* Offset Move task ? */
		if (move.pflg){
			run_offset_move ();
#ifdef DSP_OFFSET_ADDING
			if (state.mode & MD_OFFSETADDING){
				AIC_OUT(3) = _sadd (analog.x_scan, analog.x_offset);
				AIC_OUT(4) = _sadd (analog.y_scan, analog.y_offset);
			} else {
				AIC_OUT(0) = analog.x_offset; /* X Offset */
				AIC_OUT(1) = analog.y_offset; /* Y Offset */
				AIC_OUT(2) = analog.z_offset; /* Z Offset */
			}
#else
			AIC_OUT(0) = analog.x_offset; /* X Offset */
			AIC_OUT(1) = analog.y_offset; /* Y Offset */
			AIC_OUT(2) = analog.z_offset; /* Z Offset */
#endif
		}

		/* Area Scan task ?
		 * --> this may modify >> feedback.i_pl_sum << for fored slope compensation
		 * and thus it has to be executed before the feedback task,
		 * the feedback task needs to be enabled to see the effect
		 * --> can set CI/CP to small values to "contineously" disable it!
		 */
		if (scan.pflg){
			run_area_scan ();
#ifdef DSP_OFFSET_ADDING
			if (state.mode & MD_OFFSETADDING){
				AIC_OUT(3) = _sadd (analog.x_scan, analog.x_offset);
				AIC_OUT(4) = _sadd (analog.y_scan, analog.y_offset);
			} else {
				AIC_OUT(3) = analog.x_scan; /* X Scan */
				AIC_OUT(4) = analog.y_scan; /* Y Scan */
			}
#else
			AIC_OUT(3) = analog.x_scan; /* X Scan */
			AIC_OUT(4) = analog.y_scan; /* Y Scan */
#endif
		}

		
		/* Vector Probe task ?  (Bias may be changed here) */
		feedback_hold = 0;
		if (probe.pflg){
			run_probe ();
			if (probe.vector)
				if (probe.vector->options & VP_FEEDBACK_HOLD)
					feedback_hold = 1;
		} else {
			/* (re) Adjust Bias ? */
//			probe.Upos = _lsshl (analog.bias, 16);
			probe.Upos = (long)analog.bias << 16;

			if (AIC_OUT(6) != analog.bias)
				run_bias_adjust ();
		}
		

		/* FeedBack (FB) task ?  (evaluates several conditions and runs in various modes) */

		if (!feedback_hold){ /* may be freezed by probing process */
			/* Let's check out, if the feedback loop is really running. */
			feedback_hold = 1; 

		/* check if PID flag, EXTFB flag (+ treshold check...) are set */
		if ((state.mode & (MD_EXTFB | MD_PID)) == (MD_EXTFB | MD_PID) ?
		    (*(((int*)&iobuf)+external.FB_control_channel) <= external.FB_control_treshold) : state.mode & MD_PID)
			{
				if ( !(AS_ch2nd_constheight_enabled && scan.pflg)){ // skip in 2nd const height mode!
					feedback_hold = 0; 
					if (state.mode & MD_LOG)
						asm_feedback_log (); // logarith mode (STM)
					else{
#ifdef DSP_LIN_DFM_FUZZYMIX_OPTION
						if (state.mode & MD_DFM_FUZZY){ // enable DFM-FUZZY control
							AIC_IN(1) = _ssub (AIC_IN(1), dfm_fuzzymix.level);
							if (AIC_IN(1) > 0){
								tmpsum = AIC_IN(5);
								tmpsum = _smac (tmpsum, AIC_IN(1), dfm_fuzzymix.gain);
								AIC_IN(5) = _lsshl (tmpsum, -15);
							}
						}
#endif
						asm_feedback_lin (); // linear mode (AFM)
					}
				}
			} else {
				if (state.mode & MD_ZTRAN) // use external Z, inverted
					feedback.z = AIC_OUT(6) = (-AIC_IN(7));
			}

		}


		/* external watch task ? -- pass variable out on channel 7 -- no FIR */
		if (state.mode & MD_WATCH)
		{
			switch(external.watch_value){
				//default: AIC_OUT(7) = 0;
				case EXTERNAL_FEEDBACK:
					AIC_OUT(7) = _sadd(feedback_hold * _ssub(external.watch_max, external.watch_min), external.watch_min);
					break;
					// AIC_OUT(7) = feedback_hold * (external.watch_max - external.watch_min) + external.watch_min;
				case EXTERNAL_OFFSET_X:
					AIC_OUT(7) = analog.x_offset;
					break;
				case EXTERNAL_LOG:
					AIC_OUT(7) = feedback.ist;
					break;
				case EXTERNAL_DELTA:
					AIC_OUT(7) = feedback.delta;
					break;
			}
		}
		else AIC_OUT(7) = 0;




		/* Run Autoapproch/Movercontrol task ? */
		if (autoapp.pflg){
			if (autoapp.pflg==2)
				autoapp.pflg = 0;
			else
				run_autoapp ();

			if (autoapp.mover_mode & AAP_MOVER_XYOFFSET){
				AIC_OUT(0) = analog.x_offset; /* X Offset */
				AIC_OUT(1) = analog.y_offset; /* Y Offset */
			} else if (autoapp.mover_mode & AAP_MOVER_XYSCAN){
				AIC_OUT(3) = analog.x_offset; /* X Scan */
				AIC_OUT(4) = analog.y_offset; /* Y Scan */
			} else if (autoapp.mover_mode & AAP_MOVER_XYMOTOR){
				AIC_OUT(7) = analog.x_offset; /* X on Motor */
			} else if (autoapp.mover_mode & AAP_MOVER_ZSCANADD){
				/* add to Z -- waveform needs t obe shifeted correctly to take care of offset and Z-polarity */
				AIC_OUT(5) = _sadd (AIC_OUT(5), analog.x_offset);
			} // else no output !!
		}

		/* Run CoolRunner Out puls(es) task ? */
		if (CR_out_pulse.pflg)
			run_CR_out_pulse ();

		/* AIC data processing for slow smooth response */
		if (state.mode & MD_AIC_SLOW){
			analog.aic_avg[6] = _lsadd (analog.aic_avg[6], AIC_IN(6));
			analog.aic_avg[6] = _lssub (analog.aic_avg[6], analog.aic6_pipe[pipi]);
			analog.aic6_pipe[pipi] = AIC_IN(6);
			analog.aic_avg[7] = _lsadd (analog.aic_avg[7], AIC_IN(7));
			analog.aic_avg[7] = _lssub (analog.aic_avg[7], analog.aic7_pipe[pipi]);
			analog.aic7_pipe[pipi] = AIC_IN(7);

			memb[0] = _lsadd (memb[0], AIC_IN(0));
			memb[1] = _lsadd (memb[1], AIC_IN(1));
			memb[2] = _lsadd (memb[2], AIC_IN(2));
			memb[3] = _lsadd (memb[3], AIC_IN(3));
			memb[4] = _lsadd (memb[4], AIC_IN(4));
			memb[5] = _lsadd (memb[5], AIC_IN(5));
			memb[6] = _lsadd (memb[6], AIC_IN(6));
			memb[7] = _lsadd (memb[7], AIC_IN(7));

			// only one length and only AIC6,7 contineously by 128 yet.
			if (++scnt == analog.length[6]){
				analog.aic_slow[0] = memb[0];	
				analog.aic_slow[1] = memb[1];	
				analog.aic_slow[2] = memb[2];	
				analog.aic_slow[3] = memb[3];	
				analog.aic_slow[4] = memb[4];	
				analog.aic_slow[5] = memb[5];	
				analog.aic_slow[6] = memb[6];	
				analog.aic_slow[7] = memb[7];	
				memb[0] = memb[1] = memb[2] = memb[3] = memb[4] 
					= memb[5] = memb[6] = memb[7] = 0;
				scnt = 0;
			}
 
			if (++pipi == 128) 
				pipi = 0;
		}

		/* Bias AIC-out offset compensation ? */
		if (state.mode & MD_OFFSETCOMP){
			// store Bias; apply Offset Compensation now
			mout6_bias = AIC_OUT(6);
			AIC_OUT(6) = _ssub(AIC_OUT(6), analog.out_offset[6]);

			// same procedure for AICout0,1,2 -- mirror and adjust
			mout_orig[0] = AIC_OUT(0);
			mout_orig[1] = AIC_OUT(1);
			mout_orig[2] = AIC_OUT(2);
			AIC_OUT(0) = _ssub(AIC_OUT(0), analog.out_offset[0]);
			AIC_OUT(1) = _ssub(AIC_OUT(1), analog.out_offset[1]);
			AIC_OUT(2) = _ssub(AIC_OUT(2), analog.out_offset[2]);
		}

		/* Allow AIC gain reconfiguration ? */
		if (state.mode & MD_AIC_RECONFIG){
			state.mode &= ~MD_AIC_RECONFIG;
			// switch mode temporary
			state.DataProcessMode = AIC_REQUEST_RECONFIG;
		}
		
		break;

	case AIC_REQUEST_RECONFIG:
		state.DataProcessMode = AIC_DATA_PROCESS_NORMAL;
		break;

	case AIC_OFFSET_COMPENSATION:
		state.DataProcessMode = AIC_OFFSET_CALCULATION;
		blcklen = 8300;
		analog.offset[0] = analog.offset[1] = analog.offset[2] = analog.offset[3] = analog.offset[4] 
			= analog.offset[5] = analog.offset[6] = analog.offset[7] = 0;
		memb[0] = memb[1] = memb[2] = memb[3] = memb[4] 
			= memb[5] = memb[6] = memb[7] = 0;
		/* no break here, go on to Offset Calculation now! */

	case AIC_OFFSET_CALCULATION:
		/* some initial delay */
		if (--blcklen < 8192){
			memb[0] += AIC_IN(0);
			memb[1] += AIC_IN(1);
			memb[2] += AIC_IN(2);
			memb[3] += AIC_IN(3);
			memb[4] += AIC_IN(4);
			memb[5] += AIC_IN(5);
			memb[6] += AIC_IN(6);
			memb[7] += AIC_IN(7);
		   	
			if (blcklen == 0){
				memb[0] >>= 13;
				analog.offset[0] = (int)memb[0];
				memb[1] >>= 13;
				analog.offset[1] = (int)memb[1];
				memb[2] >>= 13;
				analog.offset[2] = (int)memb[2];
				memb[3] >>= 13;
				analog.offset[3] = (int)memb[3];
				memb[4] >>= 13;
				analog.offset[4] = (int)memb[4];
				memb[5] >>= 13;
				analog.offset[5] = (int)memb[5];
				memb[6] >>= 13;
				analog.offset[6] = (int)memb[6];
				memb[7] >>= 13;
				analog.offset[7] = (int)memb[7];
				state.mode = state.last_mode;   // now ready for control!
				state.DataProcessMode = AIC_DATA_PROCESS_NORMAL; // switch to normal dataprocessing mode
			}
		}
		/* Set all outputs to zero */ 
		AIC_OUT(0) = 0;
		AIC_OUT(1) = 0;
		AIC_OUT(2) = 0;
		AIC_OUT(3) = 0;
		AIC_OUT(4) = 0;
		AIC_OUT(5) = 0;
		AIC_OUT(6) = 0;
		AIC_OUT(7) = 0;
		break;
	}
	
	/* increment DSP blink statemaschine's counter and time reference */
	++state.BLK_count;
	
	/* Compute DataTime */
//*	state.DataProcessTime -= *(int*)TIM1;

	/* Load IdleTime */
//*	IdleTimeTmp = *(int*)TIM1;

	/* Load Peak Detection */
	if (state.DataProcessTime > state.DataProcessTime_Peak){
		 state.DataProcessTime_Peak = state.DataProcessTime;
		 state.IdleTime_Peak = state.IdleTime;
	}
}



