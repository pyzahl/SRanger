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


#include "main_dataexchange.h"
#include "rtengine.h"

/* compensate for X AIC pipe delay */
#define NULL ((void *) 0)
#define PIPE_LEN (5)

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern PROBE            probe;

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

#define PROBE_READY         0
#define PROBE_START_RAMP    1
#define PROBE_START_LOCKIN  2
#define PROBE_RUN_RAMP      10
#define PROBE_RUN_LOCKIN    11
#define PROBE_FINISH        20


#define SINE_GEN


#define SPECT_SIN_LEN_7    128                   /* sine table length, must be a power of 2 */
// #define SPECT_SIN_LEN_9    512                   /* sine table length, must be a power of 2 */
// #define SPECT_SIN_LEN_10   1024                  /* sine table length, must be a power of 2 */

#ifdef  SPECT_SIN_LEN_7
#define SPECT_SIN_LEN      SPECT_SIN_LEN_7
#define PHASE_FACTOR_Q15   11651    /* (1<<15)*SPECT_SIN_LEN/360 */
#define PHASE_FACTOR_Q19   364      /* (1<<15)*SPECT_SIN_LEN/360/(1<<4) */
#define AC_TAB_INC         1

// calc: 
// pi=acos(0)*2; for(i=0; i<128; ++i) { if(i%8==0) printf("\n\t"); printf("%6d, ",int(40000.5+(2^15-1)*sin(2*pi*i/128.))-40000); }
int PRB_sintab[SPECT_SIN_LEN_7] = {
             0,   1608,   3212,   4808,   6393,   7962,   9512,  11039, 
         12539,  14010,  15446,  16846,  18204,  19519,  20787,  22005, 
         23170,  24279,  25329,  26319,  27245,  28105,  28898,  29621, 
         30273,  30852,  31356,  31785,  32137,  32412,  32609,  32728, 
         32767,  32728,  32609,  32412,  32137,  31785,  31356,  30852, 
         30273,  29621,  28898,  28105,  27245,  26319,  25329,  24279, 
         23170,  22005,  20787,  19519,  18204,  16846,  15446,  14010, 
         12539,  11039,   9512,   7962,   6393,   4808,   3212,   1608, 
             0,  -1608,  -3212,  -4808,  -6393,  -7962,  -9512, -11039, 
        -12539, -14010, -15446, -16846, -18204, -19519, -20787, -22005, 
        -23170, -24279, -25329, -26319, -27245, -28105, -28898, -29621, 
        -30273, -30852, -31356, -31785, -32137, -32412, -32609, -32728, 
        -32767, -32728, -32609, -32412, -32137, -31785, -31356, -30852, 
        -30273, -29621, -28898, -28105, -27245, -26319, -25329, -24279, 
        -23170, -22005, -20787, -19519, -18204, -16846, -15446, -14010, 
        -12539, -11039,  -9512,  -7962,  -6393,  -4808,  -3212,  -1608
};
int PRB_sinreftabA[SPECT_SIN_LEN_7] = {
             0,   1608,   3212,   4808,   6393,   7962,   9512,  11039, 
         12539,  14010,  15446,  16846,  18204,  19519,  20787,  22005, 
         23170,  24279,  25329,  26319,  27245,  28105,  28898,  29621, 
         30273,  30852,  31356,  31785,  32137,  32412,  32609,  32728, 
         32767,  32728,  32609,  32412,  32137,  31785,  31356,  30852, 
         30273,  29621,  28898,  28105,  27245,  26319,  25329,  24279, 
         23170,  22005,  20787,  19519,  18204,  16846,  15446,  14010, 
         12539,  11039,   9512,   7962,   6393,   4808,   3212,   1608, 
             0,  -1608,  -3212,  -4808,  -6393,  -7962,  -9512, -11039, 
        -12539, -14010, -15446, -16846, -18204, -19519, -20787, -22005, 
        -23170, -24279, -25329, -26319, -27245, -28105, -28898, -29621, 
        -30273, -30852, -31356, -31785, -32137, -32412, -32609, -32728, 
        -32767, -32728, -32609, -32412, -32137, -31785, -31356, -30852, 
        -30273, -29621, -28898, -28105, -27245, -26319, -25329, -24279, 
        -23170, -22005, -20787, -19519, -18204, -16846, -15446, -14010, 
        -12539, -11039,  -9512,  -7962,  -6393,  -4808,  -3212,  -1608
};
int PRB_sinreftabB[SPECT_SIN_LEN_7] = {
             0,   1608,   3212,   4808,   6393,   7962,   9512,  11039, 
         12539,  14010,  15446,  16846,  18204,  19519,  20787,  22005, 
         23170,  24279,  25329,  26319,  27245,  28105,  28898,  29621, 
         30273,  30852,  31356,  31785,  32137,  32412,  32609,  32728, 
         32767,  32728,  32609,  32412,  32137,  31785,  31356,  30852, 
         30273,  29621,  28898,  28105,  27245,  26319,  25329,  24279, 
         23170,  22005,  20787,  19519,  18204,  16846,  15446,  14010, 
         12539,  11039,   9512,   7962,   6393,   4808,   3212,   1608, 
             0,  -1608,  -3212,  -4808,  -6393,  -7962,  -9512, -11039, 
        -12539, -14010, -15446, -16846, -18204, -19519, -20787, -22005, 
        -23170, -24279, -25329, -26319, -27245, -28105, -28898, -29621, 
        -30273, -30852, -31356, -31785, -32137, -32412, -32609, -32728, 
        -32767, -32728, -32609, -32412, -32137, -31785, -31356, -30852, 
        -30273, -29621, -28898, -28105, -27245, -26319, -25329, -24279, 
        -23170, -22005, -20787, -19519, -18204, -16846, -15446, -14010, 
        -12539, -11039,  -9512,  -7962,  -6393,  -4808,  -3212,  -1608
};
#endif




#define SPECT_SIN_LEN_MSK  (SPECT_SIN_LEN-1)     /* "modulo" mask */
#define LOCKIN_ILN         8                     /* LockIn Interval interleave number */
#define PRB_SE_DELAY       (LOCKIN_ILN + 2)    /* Start/End Delay */

extern DSP_INT      prbdf;

int PRB_store_nx_init[3];
int PRB_store_nx_finish[3];
int PRB_store_nx;

int AC_tab_inc = 1;
int PRB_ki;
int PRB_ref1stA;
int PRB_ref2ndA;
int PRB_ref1stB;
int PRB_ref2ndB;
int PRB_AveCount;
int PRB_modindex;
int PRB_ACPhIdxA;
int PRB_ACPhIdxB;
int PRB_ACPhIdxdBA;
long PRB_ACPhaseA32;
long PRB_data_sum;
long PRB_korrel_sum1stA[LOCKIN_ILN];
long PRB_korrel_sum2ndA[LOCKIN_ILN];
long PRB_korrel_sum1stB[LOCKIN_ILN];
long PRB_korrel_sum2ndB[LOCKIN_ILN];

long PRB_AIC_data_sum[9];
int PRB_AIC_num_samples;

int  PRB_Trk_state;
int  PRB_Trk_i;
int  PRB_Trk_ie;
long PRB_Trk_ref;

#define HRVALUE_TO_16(VALUE32)  _lsshl (VALUE32, -16)

void sine_sdb32(int *cr, int *ci, int deltasRe, int deltasIm){
	long RealP,ImaP,Error_e;
	long RealP_Hi,ImaP_Hi,Error_int;
	
	// *********** Sinus calculation -- reverted to 32bit from 64bit precision

	//    Real part calculation : crdr - cidi
	//  Q31*Q31 - Q31*Q31=Q62
	//  For cr=2147483647 and deltasRe=2129111627
	//      ci=0 and  deltasIm=280302863
	//  crdr - cidi = 2129111626 Q31 (RealP_Hi)
	//  RealP=4572232401620063669

//	RealP=((long)cr[0] * (long)deltasRe) - ((long)ci[0] * (long)deltasIm);
//	RealP_Hi=(long)(RealP>>15); //Q32 to Q15

	RealP    = _lssub (_lsmpy (cr[0], deltasRe), _lsmpy (ci[0], deltasIm));
	RealP_Hi = _lsshl (RealP, -15);

	//    Imaginary part calculation : drci + crdi
	//  Q15*Q15 - Q15*Q15=Q32
	//  drci - crdi= -280302863 Q31 (ImaP_Hi)
	//  ImaP=-601945814499781361

//	ImaP=((long)ci[0] * (long)deltasRe) + ((long)cr[0] * (long)deltasIm);
//	ImaP_Hi=(long)(ImaP>>15); //Q62 to Q31

	ImaP    = _lsadd (_lsmpy (ci[0], deltasRe), _lsmpy (cr[0], deltasIm));
	ImaP_Hi = _lsshl (ImaP, -15);

	//    e=Error/2 = (1 - (cr^2+ci^2))/2
	//  e=(Q62 - Q62 - Q62))>>32 --> Q30 (so Q31/2)
	//  4611686018427387903 - (-280302863*-280302863) - (2129111626*2129111626)
	//  Error_e=4611686018427387903 - 78569695005996769 - 4533116315968363876
	//  Error_e = 7453027258
	//  Error_int = 1

	Error_e=0x3FFFFFFF; //1073741823
//	Error_e=Error_e - ((long)ImaP_Hi*(long)ImaP_Hi) - ((long)RealP_Hi*(long)RealP_Hi);
//	Error_int=(long)(Error_e>>16); //Q32 to Q15 plus /2
	Error_e   = _lssub (Error_e, _lssub (_lsmpy (ImaP_Hi, ImaP_Hi), _lsmpy (RealP_Hi, RealP_Hi)));
	Error_int = _lsshl (Error_e, -16);

	//    Update Cre and Cim
	//  Cr=Cr(1-e)=Cr-Cr*e // Q62 - Q31*Q31
	//  Ci=Ci(1-e)=Ci-Ci*e
	//  ImaP=-601945814499781361 - 1*-280302863 = -601945814219478498
	//  ci[0]=-280302862
	//  RealP=4572232401620063669 - 1*2129111626 = 4572232399490952043
	//  cr[0]=2129111625

//	ImaP=ImaP + ((long)ImaP_Hi*(long)Error_int);
//	ImaP_Hi=(long)(ImaP>>15); //Q62 to Q31
	ImaP    = _lsadd (ImaP, _lsmpy (ImaP_Hi, Error_int));
	ImaP_Hi = _lsshl (ImaP, -15);

	if (ImaP_Hi>32767)ImaP_Hi=32767;
	if (ImaP_Hi<-32767)ImaP_Hi=-32767;
	ci[0]=(int)ImaP_Hi;

//	RealP=RealP + ((long)RealP_Hi*(long)Error_int);
//	RealP_Hi=(long)(RealP>>15); //Q62 to Q31
	RealP    = _lsadd (RealP, _lsmpy (RealP_Hi, Error_int));
	RealP_Hi = _lsshl (RealP, -15);

	if (RealP_Hi>32767)RealP_Hi=32767;
	if (RealP_Hi<-32767)RealP_Hi=-32767;
	cr[0]=(int)RealP_Hi;
}


// digital LockIn, computes 0., 1st, 2nd order Amplitudes, generates reference/bias sweep, phase correction for 1st and 2nd order
run_lockin (){
	int i;

        // LockIn Korrel func:  Amp = 2pi/nN Sum_{i=0..nN} I(i2pi/nN) sin(i2pi/nN + Delta)
        // tab used: PRB_sintab[i] = sin(i*2.*MATH_PI/SPECT_SIN_LEN);

#define Uin         AIC_IN(0)                // LockIn Data Signal 

        /* read DAC 0 (fixed to this (may be changed) channel for LockIn)
         * summ up avgerage
         * summ up korrelation product to appropriate korrel sum interleave buffer 
         */

// 		AvgData += Uin
	PRB_data_sum = _lsadd (PRB_data_sum, Uin);

//      PRB_korrel_sum1st[PRB_ki] += PRB_ref1st * Uin;

	PRB_korrel_sum1stA[PRB_ki] = _lsadd (PRB_korrel_sum1stA[PRB_ki], _lsshl ( _lsmpy (PRB_ref1stA, Uin), -16));
	PRB_korrel_sum1stB[PRB_ki] = _lsadd (PRB_korrel_sum1stB[PRB_ki], _lsshl ( _lsmpy (PRB_ref1stB, Uin), -16));

//	PRB_korrel_sum1st[PRB_ki] = _smac (PRB_korrel_sum1st[PRB_ki], PRB_ref1st, Uin);

	PRB_korrel_sum2ndA[PRB_ki] = _lsadd (PRB_korrel_sum2ndA[PRB_ki], _lsshl ( _lsmpy (PRB_ref2ndA, Uin), -16));
	PRB_korrel_sum2ndB[PRB_ki] = _lsadd (PRB_korrel_sum2ndB[PRB_ki], _lsshl ( _lsmpy (PRB_ref2ndB, Uin), -16));
                
	// average periods elapsed?
        if (PRB_AveCount >= probe.AC_nAve){
                PRB_AveCount = 0;
                probe.LockIn_1stA = PRB_korrel_sum1stA[0]; 
                probe.LockIn_1stB = PRB_korrel_sum1stB[0]; 
                probe.LockIn_2ndA = PRB_korrel_sum2ndA[0]; 
                probe.LockIn_2ndB = PRB_korrel_sum2ndB[0]; 

		// build korrelation sum
                for (i = 1; i < LOCKIN_ILN; ++i){
//                      LockInData += PRB_korrel_sum1st[i]
                        probe.LockIn_1stA = _lsadd (probe.LockIn_1stA, PRB_korrel_sum1stA[i]);
                        probe.LockIn_1stB = _lsadd (probe.LockIn_1stB, PRB_korrel_sum1stB[i]);
                        probe.LockIn_2ndA = _lsadd (probe.LockIn_2ndA, PRB_korrel_sum2ndA[i]);
                        probe.LockIn_2ndB = _lsadd (probe.LockIn_2ndB, PRB_korrel_sum2ndB[i]);
		}

		// data is ready now: probe.LockIn_1st, _2nd, _0
                if(probe.AC_ix >= 0)
			probe.LockIn_0 = PRB_data_sum; 

                ++probe.AC_ix;

                if (++PRB_ki >= LOCKIN_ILN)
                        PRB_ki = 0;

		// reset korrelation and average sums
                PRB_korrel_sum1stA[PRB_ki] = 0;
                PRB_korrel_sum1stB[PRB_ki] = 0;
                PRB_korrel_sum2ndA[PRB_ki] = 0;
                PRB_korrel_sum2ndB[PRB_ki] = 0;
		PRB_data_sum = 0;
        }

	PRB_modindex += AC_tab_inc;
        if (PRB_modindex >= SPECT_SIN_LEN){
                PRB_modindex=0;
                ++PRB_AveCount;
        }

        PRB_ref1stA = PRB_sintab[PRB_modindex];
//      write_dac (BASEBOARD, 3, PRB_XPos + PRB_ACAmp * PRB_ref);
	AIC_OUT(6) = _lsshl (_smac (probe.Upos, PRB_ref1stA, probe.AC_amp), -16);

        // correct phases
	PRB_ref1stA = PRB_sinreftabA[(PRB_modindex + SPECT_SIN_LEN-PIPE_LEN*AC_tab_inc + PRB_ACPhIdxA) & SPECT_SIN_LEN_MSK];
	PRB_ref1stB = PRB_sinreftabB[(PRB_modindex + SPECT_SIN_LEN-PIPE_LEN*AC_tab_inc + PRB_ACPhIdxB) & SPECT_SIN_LEN_MSK];
	PRB_ref2ndA = PRB_sinreftabA[((PRB_modindex<<1) + SPECT_SIN_LEN-PIPE_LEN*AC_tab_inc + PRB_ACPhIdxA) & SPECT_SIN_LEN_MSK];
	PRB_ref2ndB = PRB_sinreftabB[((PRB_modindex<<1) + SPECT_SIN_LEN-PIPE_LEN*AC_tab_inc + PRB_ACPhIdxB) & SPECT_SIN_LEN_MSK];
}
