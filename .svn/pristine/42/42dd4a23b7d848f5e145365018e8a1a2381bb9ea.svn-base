/* SRanger MK2 and Gxsm - Gnome X Scanning Microscopy Project
 * universal STM/AFM/SARLS/SPALEED/... controlling and
 * data analysis software
 *
 * Important Notice:
 * ===================================================================
 * THIS FILES HAS TO BE IDENTICAL WITH THE CORESPONDING
 * SRANGER-DSP-SOFT SOURCE FILE (same name) AND/OR OTHER WAY ROUND!!
 * It's included in both, the SRanger and Gxsm-2.0 CVS tree for easier
 * independend package usage.
 * ===================================================================
 *
 * Copyright (C) 1999-2011 Percy Zahl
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

/* MK3 Note: all addresses and data are 32bit (LONG) */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

#ifndef __MK3_FB_SPM_DATAEXCHANGE_H
#define __MK3_FB_SPM_DATAEXCHANGE_H

/* Special Features Config */

/** define DSP_OFFSET_ADDING if the XY-Offset should be added to the XY-Scan-Position, 
 * no XY-Offset output if defined! 
 */
#define DSP_OFFSET_ADDING

/** define DSP_PROBE_AIC_AVG if AIC_in_0..5 should be integrated and normalized while Vector probe (inbetween points)
 */
#define DSP_PROBE_AIC_AVG

/** define DSP_AS_AIC_AVG if AIC_in_0..5 & Zout should be integrated and normalized while area scan (inbetween points)
 */
#define DSP_AS_AIC_AVG

/** define DSP_PROBE_VECTOR_PROGRAM if the Vector table shall be programmable with loops, enable vector micro kernel
 */
#define DSP_PROBE_VECTOR_PROGRAM

/** define AIC_STOPMODE_ENABLE if the (maybe needed only for testing) AIC-Stop mode shall be availabe
 */
/* #define AIC_STOPMODE_ENABLE -- trouble if restart attempt!!! -- */


/** DSP-Soft Identification */

#define FB_SPM_MAGIC_ADR  0x10F13F00 /**< Magic struct is at this fixed addess in external SRAM */
#define FB_SPM_MAGIC     0x3202EE01

/* Features Description */

#define USE_PLL_API
#ifdef USE_PLL_API
# define FB_SPM_FEATURES_PLL "enabled"
#else
# define FB_SPM_FEATURES_PLL "disabled"
#endif

#ifdef DSP_OFFSET_ADDING
# define FB_SPM_FEATURES_OFFSET_ADDING "enabled"
#else
# define FB_SPM_FEATURES_OFFSET_ADDING "disabled"
#endif

#ifdef DSP_PROBE_AIC_AVG
# define FB_SPM_FEATURES_AIC_INT "Yes"
#else
# define FB_SPM_FEATURES_AIC_INT "No"
#endif

#ifdef DSP_AS_AIC_AVG
# define FB_SPM_FEATURES_AIC_AS_INT "Yes"
#else
# define FB_SPM_FEATURES_AIC_AS_INT "No"
#endif

#ifdef DSP_PROBE_VECTOR_PROGRAM
# define FB_SPM_FEATURES_VECTOR_PRG "Yes"
#else
# define FB_SPM_FEATURES_VECTOR_PRG "No"
#endif

#ifdef DSP_Z0_SLOPE_COMPENSATION
# define FB_SPM_FEATURES_DSP_Z0_SLOPE_COMPENSATION "Yes"
#else
# define FB_SPM_FEATURES_DSP_Z0_SLOPE_COMPENSATION "No"
#endif


/** Define to enable Watch Vars -- dbg purpose only */
#define WATCH_ENABLE


// these are checked/compared with the Gxsm-build and must match!
// -- otherwise you exactly need to know/be sure what you are doing --
// -- odd things like changed data structures, etc.., could break data transfer --
#define FB_SPM_SOFT_ID   0x00001002 /* FB_SPM sofware id */
#define FB_SPM_VERSION   0x00003023 /* FB_SPM main Version, BCD: 00.00 */
#define FB_SPM_DATE_YEAR 0x00002013 /* Date: Year/MM/DD, BCD */
#define FB_SPM_DATE_MMDD 0x00001230 /* Date: Month/Day, BCD */

#define FB_SPM_FEATURES     \
	"Version: Meetinghouse Warrior\n"\
	"MK3Pro-A810/PLL+PAC Platform:\n\n" \
	"4 Source Feedback Mix: Yes\nFB-EXT: Option\nFB-watch, FB_MIX: negate mode: Yes, FUZZY/LOG: Yes\n"\
	"dynamic current IIR: Yes\n"\
	"PLL: " FB_SPM_FEATURES_PLL "\n"\
	"SCAN: Yes, Pause/Resume: Yes, Fast X-Sine mode: Yes, 2nd-Zoff-scan AKTIVE, Z[16], AIC0-7[16], dIdV/ddIdV/LckI0/Count[32]! AIC_INT: " FB_SPM_FEATURES_AIC_AS_INT "\n" \
	"Scan and Offset: vector moves\n" \
	"MOVER,APP+ChanSelect: Yes, AAP GPIO pulse: Yes and general GPIO, IW/phase: Yes\n"\
	"VPROBE: Yes, AIC0-7\nVPROBE-AICdnxINT: " FB_SPM_FEATURES_AIC_INT "\nACPROBE: Yes\nACPROBE2ND: Yes\nACphiQ19\n"\
	"VPROBE-Program-Loops: " FB_SPM_FEATURES_VECTOR_PRG "\n"\
	"DSOSZI: Yes, GPIO: Yes\n"\
	"DSP-level XY-Offset-Adding:" FB_SPM_FEATURES_OFFSET_ADDING "\n"\
	"Diff Option AIC5-AIC7 -> AIC5: Yes\n"\
	"AICout0/1/2/6 Offset Adjust: Yes\n"\
	"HR MODE FOR Z-S and X/Y-Offset: Yes, LDC option in offset move function: Yes\n"\
	"THIS IS SR-MK3-Pro with Analog810 8Ch 16bity in/out + GPIO + 2 Counters\nAnalog810 ReConfig+-Start: Yes\nHR-mode: Yes RNG: Yes\n"


// use DSP_CC for DSP CC, not if used for GXSM SRanger_HwI include file!
// ==> now defined at compile time via Makefile CC option -DDSP_CC
// #define DSP_CC

#ifdef DSP_CC  // int on C6x is 32bit, long is 40bits, long long is 64bits
typedef int            DSP_NINT;  // index, emumerations, counting, sizes
typedef unsigned int   DSP_NUINT;
typedef unsigned int   DSP_UINTA; // pointers, adresses, references
typedef short          DSP_INT16; // data
typedef unsigned short DSP_UINT16;
typedef int            DSP_INT32;
typedef unsigned int   DSP_UINT32;
typedef long           DSP_INT40; // only on DSP for temp calc
typedef unsigned long  DSP_UINT40;
typedef long long      DSP_INT64;
typedef unsigned long long  DSP_UINT64;
#else
typedef gint32   DSP_NINT;
typedef guint32  DSP_NUINT;
typedef guint32  DSP_UINTA;
typedef gint16   DSP_INT16;
typedef guint16  DSP_UINT16;
typedef gint32   DSP_INT32;
typedef guint32  DSP_UINT32;
typedef gint64   DSP_INT64;
typedef guint64  DSP_UINT64;
#endif

#ifdef DSP_CC
# define PROBE_VECTOR_P  PROBE_VECTOR*  
# define DSP_INT16_P     DSP_INT16*
# define DSP_INT32_P     DSP_INT32*
#else
# define PROBE_VECTOR_P  DSP_UINT32
# define DSP_INT16_P     DSP_UINT32
# define DSP_INT32_P     DSP_UINT32
#endif
/*
 * only used for initialisation, no floats needed on DSP, 
 * only the cc should compute this! 
 */

#define U_DA_MAX 10.0
#define U_AD_MAX 10.0
#define VOLT2DAC(U) (DSP_INT16)((U)*32767./U_DA_MAX)
#define DAC2VOLT(R) (DSP_INT16)((R)*U_AD_MAX/32767.)

/**
 * Here are all structs and constants needed for data exchange and
 * control from user frontend (Gxsm)
 * ===============================================================
 *
 * Read/Write permissions to be followed by Host are indicated by:
 * =RO -> Read Only
 * =WO -> Write Only (Read OK, but useless)
 * =RW -> Read and Write allowed
 *
 * The similar named macro "MAX_WRITE_structname" defines the max
 * allowed write length in DSP words. All host writeabe members are
 * located at the beginning of the struct.
 * 
 * Note:
 * DSP_(U)LONG type needs to be LONG-word aligned!!
 */

/**
 * definitions used for statemaschine controls 
 * ==================================================
 */

#define MD_IDLE         0x0000  /**< all zero means ready, no idle task (scan,move,probe,approch,...) is running */
#define MD_HR           0x0001  /**< High Res mode enable (Sigma-Delta resolution enhancement via bit0 for Z) */
#define MD_BLK          0x0002  /**< Blinking indicator - DSPs heartbeat */
#define MD_PID          0x0004  /**< PID-Regler activ */
#define MD_XXA          0x0008  /**< TEST/DBG A */
#define MD_OFFSETCOMP   0x0010  /**< Offset Compensation on */
#define MD_ZTRAN        0x0020  /**< Transform Z(AIC[7]) * (-1) -> AIC[6] */
#define MD_NOISE        0x0040  /**< add noise to Bias */
#define MD_OFFSETADDING 0x0080  /**< DSP-level Offset Adding */
#define MD_EXTFB        0x0100  /**< Switching external feedback control ON/OFF */
#define MD_XXB          0x0200  /**< TEST/DBG B */
#define MD_WATCH        0x0400  /**< Watching variables on OUT7 */
#define MD_AIC5M7       0x0800  /**< Software differential inputs: AIC5&7 -> mix to virtual AIC5 */
#define MD_PLL          0x1000  /**< run PLL */
#define MD_AIC_STOP     0x2000  /**< AICs can be placed in stop (no conversion will take place, dataprocess runs in dummy mode */
#define MD_AIC_RECONFIG 0x4000  /**< Request AIC Reconfig */
#define MD_DIFFIN0M1    0x8000  /**< Software differential inputs: IN0-IN1 -> IN0 */
#define MD_DIFFIN2M3    0x10000 /**< Software differential inputs: IN2-IN3 -> IN2 */

/**
 * DSP Magics Structure -- (C) 2008 by P.Zahl
 * MK2 all addresses have to be 32bit
 * Magics 0..4 -- all 32bit now, keeping order compatible.
 */
typedef struct {
	DSP_UINT32 magic;         /**< 0: Magic Number to validate entry =RO */
	DSP_UINT32 version;       /**< 1: SPM soft verion, BCD =RO */
	DSP_UINT32 year,mmdd;     /**< 2,3: year, date, BCD =RO */
	DSP_UINT32 dsp_soft_id;   /**< 4: Unique SRanger DSP software ID =RO */
	/* -------------------- Magic Symbol Table ------------------------------ */
	DSP_UINTA statemachine;  /**< 5: Address of statemachine struct =RO */
	DSP_UINTA AIC_in;        /**< 6: AIC in buffer =RO */
	DSP_UINTA AIC_out;       /**< 7: AIC out buffer =RO */
	DSP_UINTA AIC_reg;       /**< 8: AIC register (AIC control struct) =RO */
	/* -------------------- basic magic data set ends ----------------------- */
	DSP_UINTA feedback;      /**<  9: Address of feedback struct =RO */
	DSP_UINTA analog;        /**< 10: Address of analog struct =RO */
	DSP_UINTA scan;          /**< 11: Address of ascan struct =RO */
	DSP_UINTA move;          /**< 12: Address of move struct =RO */
	DSP_UINTA probe;         /**< 13: Address of probe struct =RO */
	DSP_UINTA autoapproach;  /**< 14: Address of autoapproch struct =RO */
	DSP_UINTA datafifo;      /**< 15: Address of datafifo struct =RO */
	DSP_UINTA probedatafifo; /**< 16: Address of probe datafifo struct =RO */
	DSP_UINTA scan_event_trigger;/**< 17: Address of scan_event_trigger struct =RO */
	DSP_UINTA feedback_mixer; /**< 18: Address of DFM FUZZY mix control parameter struct =RO */
	DSP_UINTA CR_out_puls;   /**< 19: Address of CoolRunner IO Out Puls action struct =RO */
	DSP_UINTA external;      /**< 20: Address of external control struct =RO */
	DSP_UINTA CR_generic_io; /**< 21: Address of CR_generic_io struct =RO */
	DSP_UINTA a810_config;   /**< 22: Address of a810_config struct =RO */
	DSP_UINTA watch;         /**< 23: Address of watch struct if available =RO */
	DSP_UINTA hr_mask;       /**< 24: Address of sigma_delta_hr_mask */
	DSP_UINTA PLL_lookup;    /**< 25: Address of PLL_lookup magics  */
	DSP_UINTA pad0; /**< --: Address of xxx struct =RO */
	DSP_INT32  life;         /**< --: life counter  =RO */
	DSP_UINT32 dummyBE;      /**< --: BE test pat =RO */
#ifdef DSP_CC
} SPM_MAGIC_DATA_LOCATIONS;
#else
} SPM_MAGIC_DATA_LOCATIONS_MK3;
#endif
#define MAX_WRITE_SPM_MAGIC_DATA_LOCATIONS 0

/**
 * Main DSP Statemachine Control Structure
 */

typedef struct {
	DSP_UINT32 set_mode;      /**< 0 mode change request: set bits =WO */
	DSP_UINT32 clr_mode;      /**< 2 mode change request: clear bits =WO */
	DSP_UINT32 mode;          /**< 4 current state =RO */
	DSP_UINT32 last_mode;     /**< 6 last state =RO */
	DSP_UINT32 BLK_count;    /**< 8 DSP counter, incremented in dataprocess =RO */
	DSP_UINT32 BLK_Ncount;   /**< 10 divider to get 1/10 sec =RO */
	DSP_UINT32 DSP_time;     /**< 12 DSP time in 1/10sec =RO */
	DSP_UINT32 DSP_tens;       /**< 14 counter to derive 1Hz heart beat =RO */
	DSP_UINT32 DataProcessTime;/**< 16 time spend in dataprocess -- performance indicator =RO */
	DSP_UINT32 IdleTime;       /**< 18time spend not in dataprocess -- performance indicator =RO */
	DSP_UINT32 DataProcessTime_Peak; /**< 20 time spend in dataprocess, peak -- performance indicator =RO */
	DSP_UINT32 IdleTime_Peak;        /**< 22 time spend not in dataprocess, peak -- performance indicator =RO */
	DSP_UINT32 DataProcessMode;/**< 24 Mode of data processing =RO */
#ifdef DSP_CC
} SPM_STATEMACHINE;
#else
} SPM_STATEMACHINE_MK3;
#endif
#define MAX_WRITE_SPM_STATEMACHINE 4

/** 
 * definitions used for Analog810 Reconfiguration
 * ==================================================
 */

typedef struct {
	DSP_UINT16 freq_div;  // = 10;  *** 75kHz *** 5 ... 65536  150kHz at N=5   Fs = Clk_in/(N * 200), Clk_in=150MHz
        DSP_UINT16 adc_range; // = 0;   *** 0: +/-10V, 1:+/-5V
        DSP_UINT16 qep_on;    // = 0x0001; *** enable managing QEP counters - disabling will free DSP io bandwidth
	DSP_UINT16 fill;
#ifdef DSP_CC
} A810_CONFIG;
#else
} A810_CONFIG_MK3;
#endif
#define MAX_WRITE_A810_CONFIG 3

/** 
 * definitions used for feedback control
 * ==================================================
 */

/** Feedback System Data/Control Block */

typedef struct {
	DSP_INT32 cp;           /* 0  0*< Const Proportional in Q15 rep =RW */
	DSP_INT32 ci;           /* 1  1*< Const Integral in Q15 rep =RW */
	DSP_INT32 cxx;          /* 2  2*< old setypt -- obsolete -- uses mixer!! */
	DSP_INT32 ca_q15;       /* 3  3*< IIR filter adapt: ca    = q_sat_limit cut-off (0:=FBW or f0_max) [Q15] */
	DSP_INT32 cb_Ic;        /* 4  4*< IIR filter adapt: cb_Ic = f_0,min/f_0,max * I_cross [32] */
	DSP_INT32 I_cross;      /* 5  6*< IIR filter adapt: I_crossover */
	DSP_INT32 I_offset;     /* 6  7*< I_offset, log start/characteristic */
	DSP_INT32 q_factor15;   /* 7  8*< IIR filter: q --  (In=1/(1+q) (I+q*In)) in Q15 */
	DSP_INT32 sollxx;       /* 8  9*< old -- "Soll Wert" Set Point (behind log trafo) =RO */
	DSP_INT32 istxx;        /* 9 10*< old -- "Ist Wert" Real System Value (behind log trafo) =RO */
	DSP_INT32 dxx;          /*10 11*< old delta -- obsolete =RO */
	DSP_INT32 i_sum;        /*12 14*< CI summing only, mirror, 32bits! =RO */
	DSP_INT32 I_iir;        /*13 16*< Current I smooth (IIR response)  =RO */
	DSP_INT32 z;            /*14 18*< "Stellwert" Feedback Control Value "Z" =RO */
	DSP_INT32 I_fbw;        /*15 19*< I full Band width */
	DSP_INT32 zxx;          /*16 20*< spacer */
	DSP_INT32 zyy;          /*17 21*< spacer */
	DSP_INT32 I_avg;        /*18 22*< not normalized, 256x */
	DSP_INT32 I_rms;        /*19 24*< not normalized, 256x */
	DSP_INT32 z32neg;       /*21 27*< spacer */
	DSP_INT32 z32;          /*22 28*< "Stellwer" Feedback Control Value "Z" in 32 bit full resolution =RO */
	DSP_INT32 watch;        /*23 30*< watch FB activity */
#ifdef DSP_CC
} SPM_PI_FEEDBACK;
#else
} SPM_PI_FEEDBACK_MK3;
#endif
#define MAX_WRITE_SPM_PI_FEEDBACK 16

/** 
 * definitions used for external control
 * ==================================================
 */

typedef struct {
	DSP_INT32 FB_control_channel;  /**< channel for external feedback control (-1 no ext FB control) =RW */
	DSP_INT32 FB_control_treshold; /**< treshold for external FB control =RW */ 
	DSP_INT32 watch_value;         /**< pass a variable out on channel 7 =RW */
	DSP_INT32 watch_min;           /**< minimum output =RW */
	DSP_INT32 watch_max;           /**< maximum output =RW */
	DSP_INT32 fb2_cp;              /**< feedback 2nd CP =RW */
	DSP_INT32 fb2_ci;              /**< feedback 2nd CI =RW */
	DSP_INT32 fb2_cd;              /**< feedback 2nd CD =RW */
	DSP_INT32 fb2_set;             /**< feedback 2nd setpoint =RW */
	DSP_INT32 fb2_bw;              /**< feedback 2nd bandwidth =RW */
	DSP_INT32 fb2_ref_ch;          /**< feedback 2nd reference (ref signal input) coding [0 = off] =RW */
	DSP_INT32 fb2_out_ch;          /**< feedback 2nd output channel =RW */
	DSP_INT32 fb2_delta;           /**< feedback 2nd delta =RW */
	DSP_INT32 fb2_delta2;          /**< feedback 2nd delta2 =RW */
	DSP_INT32 fb2_i_sum;           /**< feedback 2nd intergrator =RW */
#ifdef DSP_CC
} EXT_CONTROL;
#else
} EXT_CONTROL_MK3;
#endif
#define MAX_WRITE_EXT_CONTROL 10


/** 
 * definitions used for FUZZY DFM signal mixing
 * ==================================================
 */

typedef struct {
	DSP_INT32 level[4];           /**< 0 if FUZZY MODE: Level for FUZZY interaction =RW */
	DSP_INT32 gain[4];            /**< 4 Gain for signal in Q15 rep =RW */
	DSP_INT32 mode[4];            /**< 8 mixer mode: Bit0: 0=OFF, 1=ON (Lin mode), Bit1: 1=Log/0=Lin, Bit2: reserved (IIR/FULL), Bit3: 1=FUZZY mode, Bit4: negate input value */
	DSP_INT32 setpoint[4];        /**< 12 individual setpoint for every signal */
	DSP_INT32 src_lookup[4];      /**< 16 =0/1/2/3: defaults IN-CH0/1/2/3, IN-4..7. */
	                              /**     8=>PAC-DF-EXEC, 9=>PAC-RES-PHASE, 10=>PAC-RES-AMP, 11=>PAC-EXEC-AMPLP, 12=>PAC-EXEC-AMP */
	DSP_INT32 iir_ca_q15[4];      /**< apply IIR to channel input, IIR ca value, 0=FBW */
	DSP_INT32 iir_signal[4];      /**< IIR filtered or original signal, Q15.16 */
	DSP_INT64 f_reference;        /**< 20 PAC f-setpoint/reference to be subtracted from APC F-EXEC to get the shift the FB works on */
	DSP_INT32 exec;               /** 22 log computation of x -> lnx =WO */
	DSP_INT32 x, lnx;             /** 23,24 individual setpoint for every signal RW */
	DSP_INT32 y;                  /** 25 */
	DSP_INT32 delta;              /** 26 */
	DSP_INT32 setpoint_log[4];    /** 27 individual setpoint after log for every signal */
	DSP_INT32_P mixer_input[4];   /** 31 pointers to feedback mixer source set from lookup in statemachine on change */
	DSP_INT32 FB_IN_processed[4]; /** Q23.8 */
#ifdef DSP_CC
} FEEDBACK_MIXER;
#else
} FEEDBACK_MIXER_MK3;
#endif
#define MAX_WRITE_FEEDBACK_MIXER 42

/** 
 * definitions used for Move Offset and Scan control
 * ==================================================
 */

/** MoveTo X/Y: Offset Coordinates, Control Structure */
#define MODE_OFFSET_MOVE         1  /** < normal offset move */
#define MODE_LDC_MOVE            2  /** < Linear Drift Correction move */
#define MODE_ZOFFSET_MOVE        4  /** < Adjust Z offset */
#define MODE_ZOFFSET_AUTO_ADJUST 8  /** < Auto Adjust Z offset */

/* generic X/Y/Z vector indices */
#define i_X 0
#define i_Y 1
#define i_Z 2


typedef struct{
	DSP_INT32    start;           /**< Initiate Offset Move -- see MODE_[OFFSET | LDC]_MOVE =WO */
	DSP_INT32    nRegel;	      /**< Anzahl Reglerdurchlaeufe je Schritt =WR */
	DSP_INT32    xy_new_vec[2];   /**< new/final offset coordinates =WR */
	DSP_INT32    f_d_xyz_vec[3];      /**< dx, dy of line to move along OR in LDC mode: single LDC step every num_steps cycle  =WR */
	DSP_INT32    num_steps;       /**< num steps needed to reach final point and counter OR in LDC mode: slow down factor  =WR */
	DSP_INT32    xyz_vec[3];      /**< current offset coordinates =RO */
	DSP_INT32    pflg;            /**< process active flag -- set to 1 or 2 as copy of start mode via statemachine -- see MODE_[OFFSET | LDC]_MOVE =RO */
#ifdef DSP_CC
} MOVE_OFFSET;
#else
} MOVE_OFFSET_MK3;
#endif
#define MAX_WRITE_MOVE 16


/** Full Frame Area Scan Control Structure */
// start modes
#define AREA_SCAN_RUN            0x01
#define AREA_SCAN_START_NORMAL   0x04
#define AREA_SCAN_START_FASTSCAN 0x08
// stop modes
#define AREA_SCAN_STOP           0x01
#define AREA_SCAN_PAUSE          0x02
#define AREA_SCAN_RESUME         0x04

typedef struct{
	DSP_INT32  start;             /**< 0 Initiate Area Scan =WO */
	DSP_INT32  stop;              /**< 1 Cancel (=1) or Pause (=2) or Resume (=4) Area Scan =WO */
	DSP_INT32  rotm[4];           /**< 2,3,4,5 scan rotation matrix, Q15 =WR */
	DSP_INT32  nx_pre;            /**< 6 number of pre-scan dummy points =WR */
	DSP_INT32  dnx_probe;         /**< 7 number of positions inbetween probe points, -1==noprobe =WR */
	DSP_INT32  raster_a, raster_b;/**< 8,9 alternate probe raster scheme -1==noprobe =WR */
	DSP_INT32  srcs_xp, srcs_xm;  /**< 10,11 source channel configuration =WR */
	DSP_INT32  srcs_2nd_xp, srcs_2nd_xm;  /**< 12,13    source channel configuration =WR */
	DSP_INT32  nx, ny;            /**< 14,15  number of points to scan in x =WR */
	DSP_INT32  fs_dx, fs_dy;      /**< 16,17  32bit stepsize "scan", High Word -> DAC, Low Word -> "decimals" */
	DSP_INT32  num_steps_move_xy; /**< 18     number of move steps for vector (fm_dx,fm_dy) xy move */
	DSP_INT32  fm_dx, fm_dy, fm_dzxy; /**< 19,20,21  32bit stepsize "move" and slope in xy vec dir, High Word -> DAC, Low Word -> "decimals" */
	DSP_INT32  dnx, dny;          /**< 22,23  delta "nx": number of "DAC positions" inbetween "data points" =WR */
	DSP_INT32  Zoff_2nd_xp, Zoff_2nd_xm; /**< 24,25 Zoffset for 2nd scan in EFM/MFM/... quasi const height mode -- shared with deltasRe/Im for fast sine scan*/
        DSP_INT32  fm_dz0_xy_vec[2];  /**< 26,27 X/Y-Z0-slopes in X and Y in main XY coordinate system =WR */
        DSP_INT32  z_slope_max;       /**< 28,   fast return option */
        DSP_INT32  fast_return;       /**< 29,   fast return option */
        DSP_INT32  xyz_vec[3];        /**< 30,31,32  current X/Yposition, 32bit =RO, scan coord sys */
        DSP_INT32  xy_r_vec[2];       /**< 33,34     current X/Yposition, 32bit =RO, rotated final/offset coord sys */
        DSP_INT32  cfs_dx, cfs_dy;    /**< 35,36 copy of 32bit stepsize "scan", High Word -> DAC, Low Word -> "decimals" */
        DSP_INT32  iix, iiy, ix, iy;  /**< current inter x/y, and x/y counters =RO */
        DSP_INT32  ifr;               /**< fast return count option */
	DSP_INT32  sstate;            /**< current scan state =RO */
	DSP_INT32  pflg;              /**< process active flag =RO */
#ifdef DSP_CC
} AREA_SCAN;
#else
} AREA_SCAN_MK3;
#endif
#define MAX_WRITE_SCAN (30*2)


/** Trigger for reoccurring x-pos auto events */

typedef struct{
	DSP_INT32 trig_i_xp[8]; // 4x for bias, 4x for setpoint, == -1: off
	DSP_INT32 trig_i_xm[8];
	DSP_INT32 xp_bias_setpoint[8]; // 4x bias, 4x setpoint
	DSP_INT32 xm_bias_setpoint[8];
	DSP_INT32 pflg;
#ifdef DSP_CC
} SCAN_EVENT_TRIGGER;
#else
} SCAN_EVENT_TRIGGER_MK3;
#endif
#define MAX_WRITE_SCAN_EVENT_TRIGGER (2*4*8)

/** Vector Probe Control structure and Probe actions definition vector, one Element of a Vector Program:
 *
 * The vector list is a Vector Program (VP), i.e. we have a Vector Program Counter (VPC) to control flow.
 *
 * The PROBE structure two below holds the VPC (probe.vector), i.e. the current Vector.
 * Program Entry is probe.vector_head, i.e first Vector instruction at probe start.
 * Loop branches (ptr_next) are relative to VPC, i.e. ptr_next = -1 to repeat last Vector.
 * Normal vector program flow is linear, ++VPC, as long as ptr_final != 0, ptr_final should be 1 for normal proceeding.
 */

/**
 * Vector Probe Vector
 */
typedef struct{
	DSP_INT32    n;             /**< 0: number of steps to do =WR */
	DSP_INT32    dnx;           /**< 2: distance of samples in steps =WR */
	DSP_UINT32   srcs;          /**< 4: SRCS source channel coding =WR */
	DSP_UINT32   options;       /**< 6: Options, Dig IO, ... not yet all defined =WR */
	DSP_UINT32   ptr_fb;        /**< 8: optional pointer to new feedback data struct first 3 values of SPM_PI_FEEDBACK =WR */
	DSP_UINT32   repetitions;   /**< 9: numer of repetitions =WR */
	DSP_UINT32   i,j;           /**<10,11: loop counter(s) =RO/Zero */
	DSP_INT32    ptr_next;      /**<12: next vector (relative to VPC) until --rep_index > 0 and ptr_next != 0 =WR */
        DSP_INT32    ptr_final;     /**<13: next vector (relative to VPC), =1 for next Vector in VP, if 0, probe is done =WR */
	DSP_INT32    f_du;          /**<14: U (bias) stepwidth (32bit) =WR */
	DSP_INT32    f_dx;          /**<16: X stepwidth (32bit) =WR */
	DSP_INT32    f_dy;          /**<18: Y stepwidth (32bit) =WR */
	DSP_INT32    f_dz;          /**<20: Z stepwidth (32bit) =WR */
	DSP_INT32    f_dx0;         /**<22: X0 (offset) stepwidth (32bit) =WR */
	DSP_INT32    f_dy0;         /**<24: Y0 (offset) stepwidth (32bit) =WR */
	DSP_INT32    f_dphi;        /**<26: Phase stepwidth (32bit) +/-15.16Degree =WR */
#ifdef DSP_CC
} PROBE_VECTOR;
#else
} PROBE_VECTOR_MK3;
#endif
#define SIZE_OF_PROBE_VECTOR (2*17)

/** VP option masks */
#define VP_FEEDBACK_HOLD 0x01
#define VP_AIC_INTEGRATE 0x02
#define VP_TRACK_REF     0x04
#define VP_TRACK_UP      0x08
#define VP_TRACK_DN      0x10
#define VP_TRACK_FIN     0x20
#define VP_TRACK_SRC     0xC0
#define VP_LIMITER       0x300 // Limiter ON/OFF flag mask
#define VP_LIMITER_UP    0x100 // Limit if > value
#define VP_LIMITER_DN    0x200 // Limit if < value
#define VP_LIMIT_SRC     0xC0 // Limiter "Value" source code bit mask 0x40+0x80  00: Z (IN0), 01: I (IN1), 10: (IN2), 11: (IN3)
#define VP_GPIO_MSK      0xff0000



/**
 * Vector Probe control structure
 */
typedef struct{
	DSP_INT32     start;           /**<0: Initiate Probe =WO */
	DSP_INT32     stop;            /**<1: Cancel Probe =WO */
	DSP_INT32     LIM_up, LIM_dn;  /**<2,3: limiter value upper, lower =WR */
	DSP_INT32     AC_amp;          /**<4: digi LockIn: Amplitude -- digi LockIn used if amp>0 =WR */
	DSP_INT32     AC_frq;          /**<5: digi LockIn: Frq. =WR */
	DSP_INT32     AC_phaseA;       /**<6: digi LockIn: Phase A =WR */
	DSP_INT32     AC_phaseB;       /**<7: digi LockIn: Phase B =WR */
	DSP_INT32     AC_nAve;         /**<8: digi LockIn: #Averages =WR */
	DSP_INT32     src_lookup[4];   /**< 16 LOOKUPs  =0/1/2/3: defaults IN-CH0/1/2/3, IN-4..7. */
	DSP_INT32     prb_lookup[4];   /**< 16 LOOKUPs  =0/1/2/3: defaults IN-CH0/1/2/3, IN-4..7. */
	DSP_INT32     LockIn_lookup[4]; /**< 16 LOOKUP for LockIn A,B Inputs [MIX0...3, processed] and A,B References [Internal Sine, Ext. Signal IN-4..7] */
	DSP_INT32_P   src_input[4];    /**< 16 mapped data from lookup =0/1/2/3: defaults IN-CH0/1/2/3, IN-4..7. */
	DSP_INT32_P   prb_output[4];   /**< 16 mapped data from lookup =0/1/2/3: defaults IN-CH0/1/2/3, IN-4..7. */
	DSP_INT32_P   LockIn_input[4]; /**< 16 mapped data for LockIn A,B Inputs [MIX0...3, processed] and A,B References [Internal Sine, Ext. Signal IN-4..7] set via lookup */
	DSP_INT32     AC_ix;           /**<9: digi LockIn: index =RO/Zero */
	DSP_INT32    time;            /**<10: probe time in loops =RO */
	DSP_INT32    Upos;    	     /**<11: current "X" (probe) value =RO */
	DSP_INT32    Zpos;    	     /**<12: current "X" (probe) value =WR */
	DSP_INT32    LockIn_0;  	     /**<14: last LockIn 0 order result (avg. src) =RO */
	DSP_INT32    LockIn_1stA;     /**<16: last LockIn 1st order result =RO */
	DSP_INT32    LockIn_1stB;     /**<18: last LockIn 1st order result =RO */
	DSP_INT32    LockIn_2ndA;     /**<20: last LockIn 2nd order result =RO */
	DSP_INT32    LockIn_2ndB;     /**<22: last LockIn 2nd order result =RO */
	DSP_INT16_P  LockInRefSinTabA; /**< Address of phase shifted sin reference table =RW */
	DSP_INT32    LockInRefSinLenA; /**< Length of RefTab =RO */
	DSP_INT16_P  LockInRefSinTabB; /**< Address of phase shifted sin reference table =RW */
	DSP_INT32    LockInRefSinLenB; /**< Length of RefTab =RO */
	PROBE_VECTOR_P vector_head;  /**< pointer to head of list of probe vectors =RO/SET */
	PROBE_VECTOR_P vector;       /**< pointer to head of list of probe vectors =RO/SET */
	DSP_INT32     ix, iix, lix;         /**< counters =RO */
	DSP_INT32     state;           /**< current probe state =RO */
	DSP_INT32     pflg;            /**< process active flag =RO */
#ifdef DSP_CC
} PROBE;
#else
} PROBE_MK3;
#endif
#define MAX_WRITE_PROBE (2*(9+3*4))


/** Auto Approach and Slider/Mover Parameters */
typedef struct{
	DSP_INT32     start;           /**< Initiate =WO */
	DSP_INT32     stop;            /**< Cancel   =WO */
	DSP_INT32     mover_mode;      /**< Mover mode, one off AAP_MOVER_..., see above */
	DSP_INT32     piezo_steps;     /**< max number of repetitions */
	DSP_INT32     n_wait;          /**< delay inbetween cycels */
	DSP_INT32     u_piezo_max;     /**< Amplitude, Peak or length of waveform table */
	DSP_INT32     u_piezo_amp;     /**< Amplitude, Peak2Peak or phase offset for IW mode*/
	DSP_INT32     piezo_speed;     /**< Speed */
        DSP_UINT32    n_wait_fin;      /**< # cycles to wait and check (run FB) before finish auto app. */
        DSP_UINT32    fin_cnt;         /**< tmp count for auto fin. */
 	DSP_INT32     mv_count;        /**< "time axis" */
	DSP_INT32     mv_dir;          /**< "time direction" */
	DSP_INT32     mv_step_count;   /**< step counter */
	DSP_INT32     u_piezo;         /**< Current Piezo Voltage */
	DSP_INT32     step_next;       /**< used for motor (optional) */
	DSP_INT32     tip_mode;        /**< Tip mode, used by auto approach */
	DSP_INT32     delay_cnt;       /**< Delay count */
	DSP_INT32     ci_mult;         /**< retract speedup factor */
	DSP_INT32     cp, ci;          /**< temporary used */
	DSP_INT32     count_axis[3];   /**< */
	DSP_INT32     pflg;            /**< process active flag =RO */
#ifdef DSP_CC
} AUTOAPPROACH;
#else
} AUTOAPPROACH_MK3;
#endif
#define MAX_WRITE_AUTOAPPROACH (2*8)

#define AAP_MOVER_OFF           0 /**< all off */
#define AAP_MOVER_XP_AUTO_APP   1 /**< run in auto approach, uses "XP" for approach or other dirs if set (set mask like AAP_MOVER_XP_AUTO_APP |  AAP_MOVER_[[XY][PM]|WAVE]) */
#define AAP_MOVER_XP            2 /**< manuell XP (+, positive dir, ramp on X offset) steps */
#define AAP_MOVER_XM            4 /**< manuell XM (-, negative dir, ramp on X offset) steps */
#define AAP_MOVER_YP            6 /**< manuell YP (+, positive dir, ramp on Y offset) steps */
#define AAP_MOVER_YM            8 /**< manuell YM (-, negative dir, ramp on Y offset) steps */
#define AAP_MOVER_DIRMMSK  0x000e /**< mask for direction and wave mode */
#define AAP_MOVER_WAVE     0x0010 /**< run waveform in buffer @ 0x5000 (sharing EXTERN_DATA_FIFO_ADDRESS) */
#define AAP_MOVER_PULSE    0x0020 /**< run CR puls -- future mode, !!!not yet implemented!!! */
#define AAP_MOVER_XYOFFSET 0x1000 /**< set this bit if XY offset outputs to be used */
#define AAP_MOVER_XYSCAN   0x2000 /**< set this bit if XY scan outputs to be used */
#define AAP_MOVER_XYMOTOR  0x4000 /**< set this bit if Motor output (X only) is to be used */
#define AAP_MOVER_XXOFFSET 0x8000 /**< set this bit if Motor output (X only on X0=Y0=X-signal) is to be used */
#define AAP_MOVER_ZSCANADD 0x0800 /**< set this bit if signal should be added to Z */
#define AAP_MOVER_IWMODE   0x0100 /**< InchWorm drive mode (fwd/rev via _XP/XM on X0/Y0), 120deg phase */

#define DSOSZI_RUN          1
#define DSOSZI_ONESHOT      2
#define DSOSZI_STOP         3
#define DSOSZI_AIC_RECONFIG 10

#define DSOSZI_TRG_OFF      0
#define DSOSZI_TRG_AUTO_P   1
#define DSOSZI_TRG_AUTO_M   2
#define DSOSZI_TRG_NORMAL_P 3
#define DSOSZI_TRG_NORMAL_M 4
#define DSOSZI_TRG_SINGLE_P 5
#define DSOSZI_TRG_SINGLE_M 6


/** CR_out_puls */
typedef struct{
	DSP_INT32    start;           /**< Initiate =WO */
	DSP_INT32    stop;            /**< Cancel   =WO */
	DSP_INT32    duration;        /**< Puls duration count =WR */
	DSP_INT32    period;          /**< Puls period count =WR */
	DSP_INT32    number;          /**< number of pulses =WR */
	DSP_UINT16   on_bcode;        /**< IO value at "on", while "duration" =WR */
	DSP_UINT16   off_bcode;       /**< IO value at "off", while remaining time of period =WR */
	DSP_UINT16   reset_bcode;     /**< IO value at end/cancel =WR */
	DSP_UINT16   dummy_align;     /**< IO value at end/cancel =WR */
	DSP_INT32    io_address;      /**< IO address to use =WR */
	DSP_INT32    i_per;           /**< on counter =RO */
	DSP_INT32    i_rep;           /**< repeat counter =RO */
	DSP_INT32    pflg;            /**< process active flag =RO */
#ifdef DSP_CC
} CR_OUT_PULSE;
#else
} CR_OUT_PULSE_MK3;
#endif
#define MAX_WRITE_CR_OUT_PULS 14

/**
 * CR_generic_io (GPIO) and Counter (Rate-Meter mode) control for FPGA
 *
 */
typedef struct{
	DSP_INT32    start;           /**<  0* Initiate =WO */
	DSP_INT32    stop;            /**<  1* Cancel   =WO */
	DSP_UINT16   gpio_direction_bits;  /**<  2* GPIO direct bits (0=input, 1=output) =WO */
	DSP_UINT16   gpio_data_in;    /**<  3* GPIO Data (16 bit) care only about in-bits  =RO */
	DSP_UINT16   gpio_data_out;   /**<  4* GPIO Data (16 bit) care only about out-bits =WO */
	DSP_UINT16   gpio_dummy_align;/**<  4* -- */
	DSP_UINT32   gatetime_l_0;    /**<  5* Gatetime 0 lower 16 bits in dataprocess cycle units =RW */
	DSP_UINT32   gatetime_h_0;    /**<  6* Gatetime 0 upper 16 bits */
	DSP_UINT32   gatetime_1;      /**<  7* Gatetime 1 only 16 bits (<800ms max @ 75kHz data process) */
        DSP_UINT32   count_0;         /**<  8* most recent count 0 -- 32bit */
        DSP_UINT32   count_1;         /**< 10* most recent count 1 -- 32bit */
        DSP_UINT32   peak_count_0;    /**< 12* peak count 0 -- 32bit */
        DSP_UINT32   peak_count_1;    /**< 14* peak count 1 -- 32bit */
        DSP_UINT32   peak_holdtime;   /**< 16* *** not used yet ***=> reset via write 0 on peak counts -- 32bit */
	DSP_INT32    pflg;            /**< 18* rate-meter mode process active flag =RO */
#ifdef DSP_CC
} CR_GENERIC_IO;
#else
} CR_GENERIC_IO_MK3;
#endif
#define MAX_WRITE_CR_GENERIC_IO 14

#ifdef WATCH_ENABLE

/** WATCH -- Debugging Purpuse Only */
# define MAX_WRITE_WATCH 4
typedef struct{
	DSP_INT32     start;           /**< 0 Initiate =WO */
	DSP_INT32     stop;            /**< 1 Cancel   =WO */
	DSP_INT32     v16[16];     /**< 2..17 Watch Vars xxx16bitxxx now all 32 */
	DSP_INT32     v32[8];      /**< 18..34 Watch Vars 32bit */
	DSP_INT32     pflg;            /**< 35 process active flag =RO */
#ifdef DSP_CC
} WATCH;
#else
} WATCH_MK3;
#endif
# define WATCH16(N,X) {watch.v16[N] = X;} /* 32bit regardless now */
# define WATCH32(N,X) {watch.v32[N] = X;}
#else
# define WATCH16(N,X) {;}
# define WATCH32(N,X) {;}
#endif


#if 0
/** DUMMY Control -- Template Only */
#define MAX_WRITE_DUMMYCTRL (2*3)
typedef struct{
	DSP_INT32     start;           /**< Initiate =WO */
	DSP_INT32     stop;            /**< Cancel   =WO */
	DSP_INT32     dummyparameter;  /**< ... =WR */
	DSP_INT32     pflg;            /**< process active flag =RO */
#ifdef DSP_CC
} DUMMYCTRL;
#else
} DUMMYCTRL_MK3;
#endif
#endif

/** Analog intermediate Data Buffer */

#define ANALOG_X0_AUX 0
#define ANALOG_Y0_AUX 1
#define ANALOG_Z0_AUX 2
#define ANALOG_XS_AUX 3
#define ANALOG_YS_AUX 4
#define ANALOG_ZS_AUX 5
#define ANALOG_BIAS   6
#define ANALOG_MOTOR  7

/** Analog and Counter processed data and offset corrections */
typedef struct{
        DSP_INT16 out[8];         /** data for out request, like bias/motor updates */
        DSP_INT16 in_offset[8];   /** input offsets */
        DSP_INT16 out_offset[8];  /** output offsets */
/**  ----------------------- FPGA extended and gated counter[2] -- auto gated on sampling speed/point interval */
        DSP_UINT32 counter[2];    /** [] counts */
        DSP_UINT32 gate_time[2];  /** [] number of summing cycles */
#ifdef DSP_CC
} ANALOG_VALUES;
#else
} ANALOG_VALUES_MK3;
#endif
#define MAX_WRITE_ANALOG 8


#define DATAFIFO_LENGTH (1<<12) // in 16 bit words
#define DATAFIFO_MASK   ((DATAFIFO_LENGTH)-1)
#define DATAFIFO_MASKL  ((DATAFIFO_LENGTH>>1)-1)

/** DataFifo: data streaming control and buffer (Area Scan) */
typedef struct{
	DSP_INT32       r_position;	  /**< 0 read pos (Gxsm) (WO) by host =WO */
	DSP_INT32       w_position;   /**< 1 write pos (DSP) (RO) by host =RO */
	DSP_INT32       fill;	  /**< 2 filled indicator = max num to read =RO */
	DSP_INT32	stall;	  /**< 3 number of fifo stalls =RO */
	DSP_INT32       length;	  /**< 4 constant, buffer size =RO */
	DSP_INT32       mode;         /**< 5 data mode (short/long) =RO */
	DSP_UINT32      buffer_ul[DATAFIFO_LENGTH>>1]; /**< fifo buffer (RO) by host =RO */
#ifdef DSP_CC
} DATA_FIFO;
#else
} DATA_FIFO_MK3;
#endif
#define MAX_WRITE_DATA_FIFO (2*1)
#define MAX_WRITE_DATA_FIFO_SETUP (2*4)


// must match size declaration in CMD_SR3.cmd linker file -- attention def in CMD file is in BYTES, this here is in WORD size!!!
#define	EXTERN_PROBEDATAFIFO_LENGTH 0x1780   // 0x2800 BYTES
#define EXTERN_PROBEDATA_MAX_LEFT   0x0040


/** DataFifo: data streaming control and buffer (Vector Probe) */
typedef struct{
	DSP_UINT32    r_position;	  /**< read pos (Gxsm) (always in word size) (WO) by host =WO */
	DSP_UINT32    w_position;   /**< write pos (DSP) (always in word size) (RO) by host =RO */
	DSP_UINT32    current_section_head_position; /**< resync/verify and status info =RO */
	DSP_UINT32    current_section_index; /**< index of current section =RO */
	DSP_UINT32    fill;	      /**< filled indicator = max num to read =RO */
	DSP_UINT32    stall;	      /**< number of fifo stalls =RO */
	DSP_UINT32    length;	      /**< constant, buffer size =RO */
	DSP_INT16_P   buffer_base; /**< pointer to external memory, buffer start =RO */
	DSP_INT16_P   buffer_w;    /**< pointer to external memory =RO */
	DSP_INT32_P   buffer_l;
#ifdef DSP_CC
} DATA_FIFO_EXTERN;
#else
} DATA_FIFO_EXTERN_MK3;
#endif
#define MAX_WRITE_DATA_FIFO_EXTERN (2*1)
#define MAX_WRITE_DATA_FIFO_EXTERN_SETUP (2*6)

/** PLL Data Magics */
typedef struct{
	DSP_INT32    start;           /**<  0* 1: Re-Initiat PLL Sine, ... =WO */
	DSP_INT32    stop;            /**<  1* -- =WO */
	DSP_INT32    pflg;            /**<  0* PLL process flag =WO */

// Pointers for the acsiquition
	DSP_UINTA   pSignal1; 
	DSP_UINTA   pSignal2; 
	DSP_UINTA   Signal1; 
	DSP_UINTA   Signal2; 
	
// Block length
	DSP_UINTA   blcklen; // Max MaxSizeSigBuf-1 
	
// Sine variables
	DSP_UINTA deltaReT; 
	DSP_UINTA deltaImT; 
	DSP_UINTA volumeSine; 
 
// Phase/Amp detector time constant 
	DSP_UINTA Tau_PAC;

// Phase corrector variables
	DSP_UINTA PI_Phase_Out; 
	DSP_UINTA pcoef_Phase,icoef_Phase; 
	DSP_UINTA errorPI_Phase; 
	DSP_UINTA memI_Phase; 
	DSP_UINTA setpoint_Phase; 
	DSP_UINTA ctrlmode_Phase; 
	DSP_UINTA corrmin_Phase; 
	DSP_UINTA corrmax_Phase; 
	
// Min/Max for the output signals
	DSP_UINTA ClipMin; 
	DSP_UINTA ClipMax; 

// Amp corrector variables
	DSP_UINTA ctrlmode_Amp;
	DSP_UINTA corrmin_Amp; 
	DSP_UINTA corrmax_Amp; 
	DSP_UINTA setpoint_Amp;
	DSP_UINTA pcoef_Amp,icoef_Amp; 
	DSP_UINTA errorPI_Amp; 
	DSP_UINTA memI_Amp;
	
// LP filter selections
	DSP_UINTA LPSelect_Phase;
	DSP_UINTA LPSelect_Amp; 

// pointers to live signals
	DSP_UINTA InputFiltered;       // Resonator Output Signal
	DSP_UINTA SineOut0;            // Excitation Signal
	DSP_UINTA phase;               // Resonator Phase (no LP filter)
	DSP_UINTA PI_Phase_OutMonitor; // Excitation Freq. (no LP filter)
	DSP_UINTA amp_estimation;      // Resonator Amp. (no LP filter)
	DSP_UINTA volumeSineMonitor;   // Excitation Amp. (no LP filter) (same as volumeSine)
	DSP_UINTA Filter64Out;         // int[4] : 
	// [0] Excitation Freq. (with LP filter)
	// [1] Resonator Phase (with LP filter)
	// [2] Resonator Amp. (with LP filter)
	// [3] Excitation Amp. (with LP filter)
	DSP_INT32 pac_lib_status;
} PLL_LOOKUP;


#endif
