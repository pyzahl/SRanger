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
#include "FB_thx_dataexchange.h"

// do not need since I do not use the dsplib yet.
//#include <TMS320.h>
//#include <dsplib.h>

#include "subwoofer_fir.h"

extern STATEMACHINE  state;

extern FIR_PARAMETER fir_surround;
extern FIR_PARAMETER surround_expander;
extern FIR_PARAMETER fir_center;
extern FIR_PARAMETER fir_right;
extern FIR_PARAMETER fir_left;
extern FIR_PARAMETER dyn_comp;

extern short surround_delayline[DELAYLINE_LENGTH];
extern short gain_buffer[DELAYLINE_LENGTH];
extern short sub_buffer[DELAYLINE_LENGTH];
extern short left_delayline[DELAYLINE_LENGTH];
extern short right_delayline[DELAYLINE_LENGTH];

/* local used variables for automatic offset compensation */
int     offset[8];	    /* offset0 subtracted from AIC input0*/	    		
long    memb[8];        /* 32 bit variable used to calculate the input0 offset*/
int     blcklen;		/* Block length, used for the offset measurement*/
int     IdleTimeTmp;

int     delay=0;
int     int_length=0;
int     int_dl  = 2047;
int     int_dlk = DELAYLINE_LENGTH-2047;

long    surround;
long    center;
long    sum;
int     sur_cp; // compressed surround
int     suradd_left, suradd_right;
long    gain=0;
int     tail;
int     sur_ex; // expanded surround

int     surround_strength=0;
int     surround_gain;
int     center_gain;

int     k=0;

int     i;
short   bass=0;
short   b1=0;
short   b2=0;
int     dec_i=0;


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

				// monitor current and max left and right input signals
				surround_expander.delay[0] = iobuf.min0;
				if (surround_expander.delay[1] < _abss (surround_expander.delay[0]))
						surround_expander.delay[1] = surround_expander.delay[0];

				surround_expander.delay[2] = iobuf.min1;
				if (surround_expander.delay[3] < _abss (surround_expander.delay[2]))
						surround_expander.delay[3] = surround_expander.delay[2];

				// calc surround and center, feed surround delay line ------------
				center = surround = iobuf.min0;
				surround = _lsshl (_lssub (surround, iobuf.min1), -1);
				center   = _lsshl (_lsadd (center, iobuf.min1), -1);

				surround_delayline [k] = surround;
				left_delayline [k]  = iobuf.min0;
				right_delayline [k] = iobuf.min1;

				// Surround delayline, on AIC 4,5 ----------------------------------
				sum = 0;
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[0]) & DELAYLINE_MASK], fir_surround.gain[0]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[1]) & DELAYLINE_MASK], fir_surround.gain[1]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[2]) & DELAYLINE_MASK], fir_surround.gain[2]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[3]) & DELAYLINE_MASK], fir_surround.gain[3]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[4]) & DELAYLINE_MASK], fir_surround.gain[4]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[5]) & DELAYLINE_MASK], fir_surround.gain[5]);
				sum = _smac (sum, surround_delayline[(k+fir_surround.delay[6]) & DELAYLINE_MASK], fir_surround.gain[6]);
				sur_cp = _lsshl (sum, -15);

				// Left delayline ----------------------------------
				sum = 0;
				sum = _smac (sum, left_delayline[(k+fir_left.delay[0]) & DELAYLINE_MASK], fir_left.gain[0]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[1]) & DELAYLINE_MASK], fir_left.gain[1]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[2]) & DELAYLINE_MASK], fir_left.gain[2]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[3]) & DELAYLINE_MASK], fir_left.gain[3]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[4]) & DELAYLINE_MASK], fir_left.gain[4]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[5]) & DELAYLINE_MASK], fir_left.gain[5]);
				sum = _smac (sum, left_delayline[(k+fir_left.delay[6]) & DELAYLINE_MASK], fir_left.gain[6]);
				suradd_left = _lsshl (sum, -15);

				// Right delayline ----------------------------------
				sum = 0;
				sum = _smac (sum, right_delayline[(k+fir_right.delay[0]) & DELAYLINE_MASK], fir_right.gain[0]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[1]) & DELAYLINE_MASK], fir_right.gain[1]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[2]) & DELAYLINE_MASK], fir_right.gain[2]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[3]) & DELAYLINE_MASK], fir_right.gain[3]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[4]) & DELAYLINE_MASK], fir_right.gain[4]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[5]) & DELAYLINE_MASK], fir_right.gain[5]);
				sum = _smac (sum, right_delayline[(k+fir_right.delay[6]) & DELAYLINE_MASK], fir_right.gain[6]);
				suradd_right = _lsshl (sum, -15);

				// dynamic expander for surround signal
				gain_buffer [k] = _abss (sur_cp);
				if (int_length < int_dl){
						++int_length;
						gain = _lsadd (gain, gain_buffer [k]);
				} else {
						gain = _lssub (gain, gain_buffer [(k+int_dlk) & DELAYLINE_MASK]);
						gain = _lsadd (gain, gain_buffer [k]);
				}

				// monitor current and max surround expander gain
				surround_expander.gain[2] = _lsshl (gain, -11);
				if (surround_expander.gain[3] < surround_expander.gain[2])
						surround_expander.gain[3] = surround_expander.gain[2];

				// multiply surround with with dynamic gain factor
//				sur_ex = _lsshl (_lsmpy (_lsshl (gain, -11), sur_cp), -14);
				// sur_cp * 1.3 @ max gain (max gain = 32767)   (gain>>11 = norm gain, max = 32767)
				// sur_cp * ((gain>>11)*(1.3*(1<<14) = 21300))>>14
				sur_ex = _lsshl (_lsmpy 
								 (_lsshl (_lsmpy 
										  (_lsshl (gain, -11), dyn_comp.gain[2]), -14),
								  sur_cp), -16);
//				sur_ex = sur_cp;

				// dynamic compensation strength calculation
				// correlate/integrate out of phase amount
				if (_lsmpy (iobuf.min0, iobuf.min1) < dyn_comp.gain[0]){
						if (surround_strength < dyn_comp.delay[0]) // upper limit
								surround_strength += dyn_comp.delay[2];
				}
				else{
						if (surround_strength >= dyn_comp.delay[2]) // lower limit
								surround_strength -= dyn_comp.delay[2];
				}

				// monitor current and max surround strength indicator
				surround_expander.gain[0] = surround_strength;
				if (surround_expander.gain[1] < surround_expander.gain[0])
						surround_expander.gain[1] = surround_expander.gain[0];

				// compensate surrount amount (out of phase more) 7+[1]
				surround_gain = dyn_comp.delay[1] + surround_strength;
				sur_ex = _lsshl (_lsmpy (surround_gain, sur_ex), -12);

				// monitor current and max surround signal
				surround_expander.gain[4] = sur_ex;
				if (surround_expander.gain[5] < _abss (surround_expander.gain[4]))
						surround_expander.gain[5] = surround_expander.gain[4];

				iobuf.mout2 = (sur_ex+suradd_left) & 0xfffe;
				iobuf.mout3 = (sur_ex+suradd_right) & 0xfffe;

				iobuf.mout4 = sur_ex & 0xfffe;
				iobuf.mout5 = (sur_ex+suradd_left+suradd_right) & 0xfffe;

				// compensate center amount (in phase more)
				center_gain = dyn_comp.gain[1] - surround_strength;
				center = _lsshl (_lsmpy (center_gain, center), -13);
				iobuf.mout6 = center & 0xfffe;

				// Subwoofer (Bass) low pass decimating FIR

				bass = center;
				asm_decfir ();

				iobuf.mout7 = bass;

				++dec_i; dec_i &= 7;

				// monitor current and max subwoofer signal  (0+[5])
				surround_expander.delay[4] = center;
				if (surround_expander.delay[5] < _abss (surround_expander.delay[4]))
						surround_expander.delay[5] = surround_expander.delay[4];

				if (surround_expander.delay[6] < _abss (bass))
						surround_expander.delay[6] =  _abss (bass);
				

				++k; k &= DELAYLINE_MASK;

				if (state.mode & MD_AIC_RECONFIG){ // && k == 0
						// reset gain of dyn expander
						gain = 0;
						int_length = 0;

						// mute cycels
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



