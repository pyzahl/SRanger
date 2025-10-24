/* SRanger
 *
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001,2002 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home:
 * DSP part:  http://sranger.sf.net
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
 *
 *	dataprocess.c
 *
 *	This is the ISR of the DMA. This ISR is called at each new sample.
 */

#include "dataprocess.h"  
#include "FB_sf_dataexchange.h"

// do not need since I do not use the dsplib yet.
//#include <TMS320.h>
//#include <dsplib.h>

extern STATEMACHINE  state;

extern FIR_PARAMETER fir_rf;
extern FIR_PARAMETER fir_lf;
extern FIR_PARAMETER fir_rr;
extern FIR_PARAMETER fir_lr;

extern short right_delayline [DELAYLINE_LENGTH];
extern short left_delayline  [DELAYLINE_LENGTH];

/* local used variables for automatic offset compensation */
int     offset[8];	    /* offset0 subtracted from AIC input0*/	    		
long    memb[8];        /* 32 bit variable used to calculate the input0 offset*/
int     blcklen;		/* Block length, used for the offset measurement*/
int     IdleTimeTmp;

int     delay=0;

short   result;
long    sum;
long    center;

int     k=0;

/* This is ISR is called on each new sample.  The "mode"/statevariable
 * should be initialized with AIC_OFFSET_COMPENSATION before starting
 * the AIC/DMA isr, this assures the correct offset initialization and
 * runs the automatic offset compensation on startup.
 */

interrupt void dataprocess()
{
		/* Compute IdleTime */
		IdleTimeTmp -= *(int*)TIM1;
		state.IdleTime = IdleTimeTmp;

		/* Load DataTime */
		state.DataProcessTime = *(int*)TIM1;
	
		switch (state.DataProcessMode){
		case AIC_DATA_PROCESS_NORMAL:
				if (delay < 5) { 
						++delay;
						iobuf.mout0 = 0;	
						iobuf.mout1 = 0;	
						iobuf.mout2 = 0;	
						iobuf.mout3 = 0;	
						iobuf.mout4 = 0;	
						iobuf.mout5 = 0;		
						iobuf.mout6 = 0;	
						iobuf.mout7 = 0;	
						break; 
				}

				/* Update iobuf.min0 and iobuf.min1 with offset compensation ? */
				if (state.mode & MD_OFFSETCOMP){
						iobuf.min0 -= offset[0];
						iobuf.min1 -= offset[1];
						iobuf.min2 -= offset[2];
						iobuf.min3 -= offset[3];
						iobuf.min4 -= offset[4];
						iobuf.min5 -= offset[5];
						iobuf.min6 -= offset[6];
						iobuf.min7 -= offset[7];
				}
	
				// Pass through original to AIC 0,1 --------------------
				iobuf.mout0 = iobuf.min0 & 0xfffe;
				iobuf.mout1 = iobuf.min1 & 0xfffe;

				// feed delay lines ------------------------------------
				right_delayline [k] = iobuf.min0;
				left_delayline  [k] = iobuf.min1;

// ????????????????? no clue how to use this dsplib func right....
//				firlat(&right_delayline [k], fir_rf.gain, &result, fir_rf.delay, 1, NUM_TAPS);
// ????????????????? so donig it myself in the simple way...

				// Right/Left-Front FIR: early reflections, on AIC 2,3 ----------------------------------
				// Right-Front
				sum = 0;
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[0]) & DELAYLINE_MASK], fir_rf.gain[0]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[1]) & DELAYLINE_MASK], fir_rf.gain[1]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[2]) & DELAYLINE_MASK], fir_rf.gain[2]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[3]) & DELAYLINE_MASK], fir_rf.gain[3]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[4]) & DELAYLINE_MASK], fir_rf.gain[4]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[5]) & DELAYLINE_MASK], fir_rf.gain[5]);
				sum = _smac (sum, right_delayline[(k+fir_rf.delay[6]) & DELAYLINE_MASK], fir_rf.gain[6]);
				result = _lsshl (sum, -15);
				center = _lsshl (sum, -16);
				iobuf.mout2 = result & 0xfffe;

				// Left-Front
				sum = 0;
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[0]) & DELAYLINE_MASK], fir_lf.gain[0]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[1]) & DELAYLINE_MASK], fir_lf.gain[1]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[2]) & DELAYLINE_MASK], fir_lf.gain[2]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[3]) & DELAYLINE_MASK], fir_lf.gain[3]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[4]) & DELAYLINE_MASK], fir_lf.gain[4]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[5]) & DELAYLINE_MASK], fir_lf.gain[5]);
				sum = _smac (sum, left_delayline[(k+fir_lf.delay[6]) & DELAYLINE_MASK], fir_lf.gain[6]);
				result = _lsshl (sum, -15);
				center = _lsadd (center, _lsshl (sum, -16));
				iobuf.mout3 = result & 0xfffe;


				// Right/Left-Rear FIR: early reflections, on AIC 4,5 ----------------------------------
				// Right-Rear
				sum = 0;
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[0]) & DELAYLINE_MASK], fir_rr.gain[0]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[1]) & DELAYLINE_MASK], fir_rr.gain[1]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[2]) & DELAYLINE_MASK], fir_rr.gain[2]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[3]) & DELAYLINE_MASK], fir_rr.gain[3]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[4]) & DELAYLINE_MASK], fir_rr.gain[4]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[5]) & DELAYLINE_MASK], fir_rr.gain[5]);
				sum = _smac (sum, right_delayline[(k+fir_rr.delay[6]) & DELAYLINE_MASK], fir_rr.gain[6]);
				result = _lsshl (sum, -15);
				center = _lsadd (center, _lsshl (sum, -16));
				iobuf.mout4 = result & 0xfffe;

				// Left-Rear
				sum = 0;
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[0]) & DELAYLINE_MASK], fir_lr.gain[0]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[1]) & DELAYLINE_MASK], fir_lr.gain[1]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[2]) & DELAYLINE_MASK], fir_lr.gain[2]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[3]) & DELAYLINE_MASK], fir_lr.gain[3]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[4]) & DELAYLINE_MASK], fir_lr.gain[4]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[5]) & DELAYLINE_MASK], fir_lr.gain[5]);
				sum = _smac (sum, left_delayline[(k+fir_lr.delay[6]) & DELAYLINE_MASK], fir_lr.gain[6]);
				result = _lsshl (sum, -15);
				center = _lsadd (center, _lsshl (sum, -16));
				iobuf.mout5 = result & 0xfffe;

				// Center
				iobuf.mout6 = center & 0xfffe;

				// Delta original
				iobuf.mout7 = (iobuf.min0 - iobuf.min1) & 0xfffe;

				++k; k &= DELAYLINE_MASK;

				if (state.mode & MD_AIC_RECONFIG){
						delay = 0;
						state.mode &= ~MD_AIC_RECONFIG;
						// set 2nd data request bit
						iobuf.mout0 |= 1;	
						iobuf.mout1 |= 1;	
						iobuf.mout2 |= 1;	
						iobuf.mout3 |= 1;	
						iobuf.mout4 |= 1;	
						iobuf.mout5 |= 1;		
						iobuf.mout6 |= 1;	
						iobuf.mout7 |= 1;	
						// switch mode temporary
						state.DataProcessMode = AIC_REQUEST_RECONFIG;
				}

				break;

		case AIC_REQUEST_RECONFIG:
				iobuf.mout0 = 0x6800 | (aicreg.reg40)&0xff;	
				iobuf.mout1 = 0x4800 | (aicreg.reg41)&0xff;	
				iobuf.mout2 = 0x2800 | (aicreg.reg42)&0xff;	
				iobuf.mout3 = 0x0800 | (aicreg.reg43)&0xff;	
				iobuf.mout4 = 0x6800 | (aicreg.reg44)&0xff;	
				iobuf.mout5 = 0x4800 | (aicreg.reg45)&0xff;	
				iobuf.mout6 = 0x2800 | (aicreg.reg46)&0xff;	
				iobuf.mout7 = 0x0800 | (aicreg.reg47)&0xff;	
				state.DataProcessMode = AIC_DATA_PROCESS_NORMAL;
				break;

		case AIC_OFFSET_COMPENSATION:
				state.DataProcessMode = AIC_OFFSET_CALCULATION;
				blcklen = 8300;
				offset[0] = offset[1] = offset[2] = offset[3] = offset[4] 
						= offset[5] = offset[6] = offset[7] = 0;
				memb[0] = memb[1] = memb[2] = memb[3] = memb[4] 
						= memb[5] = memb[6] = memb[7] = 0;
				/* no break here, go on to Offset Calculation now! */

		case AIC_OFFSET_CALCULATION:
				/* some initial delay */
				if (--blcklen < 8192){
						memb[0] += iobuf.min0;
						memb[1] += iobuf.min1;
						memb[2] += iobuf.min2;
						memb[3] += iobuf.min3;
						memb[4] += iobuf.min4;
						memb[5] += iobuf.min5;
						memb[6] += iobuf.min6;
						memb[7] += iobuf.min7;
		   	
						if (blcklen == 0){
								memb[0] >>= 13;
								offset[0] = (int)memb[0];
								memb[1] >>= 13;
								offset[1] = (int)memb[1];
								memb[2] >>= 13;
								offset[2] = (int)memb[2];
								memb[3] >>= 13;
								offset[3] = (int)memb[3];
								memb[4] >>= 13;
								offset[4] = (int)memb[4];
								memb[5] >>= 13;
								offset[5] = (int)memb[5];
								memb[6] >>= 13;
								offset[6] = (int)memb[6];
								memb[7] >>= 13;
								offset[7] = (int)memb[7];
								state.mode = state.last_mode;   // now ready for control!
								state.DataProcessMode = AIC_DATA_PROCESS_NORMAL; // switch to normal dataprocessing mode
						}
				}
				/* Set all outputs to zero */ 
				iobuf.mout0 = 0;
				iobuf.mout1 = 0;
				iobuf.mout2 = 0;
				iobuf.mout3 = 0;
				iobuf.mout4 = 0;
				iobuf.mout5 = 0;
				iobuf.mout6 = 0;
				iobuf.mout7 = 0;
				break;
		}
	
		/* increment DSP blink statemaschine's counter and time reference */
		++state.BLK_count;
	
		/* Compute DataTime */
		state.DataProcessTime -= *(int*)TIM1;

		/* Load IdleTime */
		IdleTimeTmp = *(int*)TIM1;
}



