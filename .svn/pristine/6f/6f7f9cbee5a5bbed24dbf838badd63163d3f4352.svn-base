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
 * Copyright (C) 1999-2008 Percy Zahl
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

/* MK2 Note: all addresses are 32bit (LONG) */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

#ifndef __FB_SPM_DATAEXCHANGE_H
#define __FB_SPM_DATAEXCHANGE_H

/** DSP-Soft Identification */

#ifdef EXAMPLE_MAGIC_ADR
#undef EXAMPLE_MAGIC_ADR
#endif
#define EXAMPLE_MAGIC_ADR 0x5000    /**< Magic struct is at this fixed addess in external SRAM */
#define EXAMPLE_MAGIC     0xEE02   /* different to FB_SPM... dsp code id!!! */


// these are checked/compared with the Gxsm-build and must match!
// -- otherwise you exactly need to know/be sure what you are doing --
// -- odd things like changed data structures, etc.., could break data transfer --
#define EXAMPLE_SOFT_ID   0x1002 /* EXAMPLE sofware id */
#define EXAMPLE_VERSION   0x0001 /* EXAMPLE main Version, BCD: 00.00 */
#define EXAMPLE_DATE_YEAR 0x2019 /* Date: Year, BCD */
#define EXAMPLE_DATE_MMDD 0x0314 /* Date: Month/Day, BCD */



// use DSP_CC for DSP CC, not if used for GXSM SRanger_HwI include file!
// ==> now defined at compile time via Makefile CC option -DDSP_CC
// #define DSP_CC

#ifdef DSP_CC
typedef short DSP_INT;
typedef int   DSP_IINT;
typedef unsigned short DSP_UINT;
typedef long DSP_LONG;
typedef unsigned long DSP_ULONG;
#else
typedef gint16  DSP_INT;
typedef guint16 DSP_IINT;
typedef guint16 DSP_UINT;
typedef gint32  DSP_LONG;
typedef guint32 DSP_ULONG;
#endif

#ifdef DSP_CC
# define PROBE_VECTOR_P  PROBE_VECTOR*  
# define DSP_INT_P       DSP_INT*
# define DSP_LONG_P      DSP_LONG*
#else
# define PROBE_VECTOR_P  DSP_UINT
# define DSP_INT_P       DSP_UINT
# define DSP_LONG_P      DSP_UINT
#endif
/*
 * only used for initialisation, no floats needed on DSP, 
 * only the cc should compute this! 
 */

#define U_DA_MAX 10.0
#define U_AD_MAX 10.0
#define VOLT2DAC(U) (DSP_INT)((U)*32767./U_DA_MAX)
#define DAC2VOLT(R) (DSP_INT)((R)*U_AD_MAX/32767.)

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
 * DSP Magics Structure -- (C) 2008 by P.Zahl
 * MK2 all addresses have to be 32bit
 * Magics 0..4 -- all 32bit now, keeping order compatible.
 */

// not yet stripped....
typedef struct {
	DSP_UINT magic;         /**< 0: Magic Number to validate entry =RO */
	DSP_UINT version;       /**< 1: SPM soft verion, BCD =RO */
	DSP_UINT year,mmdd;     /**< 2,3: year, date, BCD =RO */
	DSP_UINT dsp_soft_id;   /**< 4: Unique SRanger DSP software ID =RO */
	/* -------------------- Magic Symbol Table ------------------------------ */
	DSP_UINT statemachine;  /**< 5: Address of statemachine struct =RO */
	DSP_UINT AIC_in;        /**< 6: AIC in buffer =RO */
	DSP_UINT AIC_out;       /**< 7: AIC out buffer =RO */
	DSP_UINT AIC_reg;       /**< 8: AIC register (AIC control struct) =RO */
	/* -------------------- basic magic data set ends ----------------------- */
	DSP_UINT feedback;      /**<  9: Address of feedback struct =RO */
	DSP_UINT analog;        /**< 10: Address of analog struct =RO */
	DSP_UINT scan;          /**< 11: Address of ascan struct =RO */
	DSP_UINT move;          /**< 12: Address of move struct =RO */
	DSP_UINT probe;         /**< 13: Address of probe struct =RO */
	DSP_UINT autoapproach;  /**< 14: Address of autoapproch struct =RO */
	DSP_UINT datafifo;      /**< 15: Address of datafifo struct =RO */
	DSP_UINT probedatafifo; /**< 16: Address of probe datafifo struct =RO */
	DSP_UINT data_sync_io;  /**< 17: Address of data_sync_io struct =RO */
	DSP_UINT feedback_mixer; /**< 18: Address of DFM FUZZY mix control parameter struct =RO */
	DSP_UINT CR_out_puls;   /**< 19: Address of CoolRunner IO Out Puls action struct =RO */
	DSP_UINT external;      /**< 20: Address of external control struct =RO */
	DSP_UINT CR_generic_io; /**< 21: Address of CR_generic_io struct =RO */
	DSP_UINT a810_config;   /**< 22: Address of a810_config struct =RO */
	DSP_UINT watch;         /**< 23: Address of watch struct if available =RO */
        DSP_UINT hr_mask;       /**< 24: Address of sigma_delta_hr_mask */
        DSP_UINT recorder;      /**< 25: Address of recorder -- used by PACscope tool */
	DSP_UINT dummy1, dummy2; /**< --: Address of xxx struct =RO */
	DSP_ULONG dummyl;         /**< --: Address of xxx struct =RO */
} SPM_MAGIC_DATA_LOCATIONS;
#define MAX_WRITE_SPM_MAGIC_DATA_LOCATIONS 0

/**
 * Main DSP Statemachine Control Structure
 */

typedef struct {
	DSP_UINT set_mode;      /**< mode change request: set bits =WO */
	DSP_UINT clr_mode;      /**< mode change request: clear bits =WO */
	DSP_UINT mode;          /**< current state =RO */
	DSP_UINT last_mode;     /**< last state =RO */
	DSP_ULONG BLK_count;    /**< DSP counter, incremented in dataprocess =RO */
	DSP_ULONG BLK_Ncount;   /**< divider to get 1/10 sec =RO */
	DSP_ULONG DSP_time;     /**< DSP time in 1/10sec =RO */
	DSP_INT DSP_tens;       /**< counter to derive 1Hz heart beat =RO */
	DSP_INT DataProcessTime;/**< time spend in dataprocess -- performance indicator =RO */
	DSP_INT IdleTime;       /**< time spend not in dataprocess -- performance indicator =RO */
	DSP_INT DataProcessTime_Peak; /**< time spend in dataprocess, peak -- performance indicator =RO */
	DSP_INT IdleTime_Peak;        /**< time spend not in dataprocess, peak -- performance indicator =RO */
	DSP_INT DataProcessMode;/**< Mode of data processing =RO -- obsolete */
} SPM_STATEMACHINE;
#define MAX_WRITE_SPM_STATEMACHINE 2

/** 
 * definitions used for Analog810 Reconfiguration
 * ==================================================
 */

typedef struct {
	unsigned short freq_div;  // = 10;  *** 75kHz *** 5 ... 65536  150kHz at N=5   Fs = Clk_in/(N * 200), Clk_in=150MHz
        unsigned short adc_range; // = 0;   *** 0: +/-10V, 1:+/-5V
        unsigned short qep_on;    // = 0x0001; *** enable managing QEP counters - disabling will free DSP io bandwidth
} A810_CONFIG;
#define MAX_WRITE_A810_CONFIG 3


/** Data Sync Control */

typedef struct{
	DSP_INT xyit[4];
	DSP_INT last_xyit[4];
        DSP_IINT gpiow_bits; // tmp data, mixed with generic gpio data
        DSP_IINT gpior_bits; // dummy
        DSP_INT config;
	DSP_INT tick;
	DSP_INT pflg;
} DATA_SYNC_IO;
#define MAX_WRITE_DATA_SYNC_IO (0)


/** CR_out_puls */
typedef struct{
	DSP_INT     start;           /**< Initiate =WO */
	DSP_INT     stop;            /**< Cancel   =WO */
	DSP_INT     duration;        /**< Puls duration count =WR */
	DSP_INT     period;          /**< Puls period count =WR */
	DSP_INT     number;          /**< number of pulses =WR */
	DSP_IINT    on_bcode;        /**< IO value at "on", while "duration" =WR */
	DSP_IINT    off_bcode;       /**< IO value at "off", while remaining time of period =WR */
	DSP_IINT    reset_bcode;     /**< IO value at end/cancel =WR */
	DSP_INT     io_address;      /**< IO address to use =WR */
	DSP_INT     i_per;           /**< on counter =RO */
	DSP_INT     i_rep;           /**< repeat counter =RO */
	DSP_INT     pflg;            /**< process active flag =RO */
} CR_OUT_PULSE;
#define MAX_WRITE_CR_OUT_PULS 8

/**
 * CR_generic_io (GPIO) and Counter (Rate-Meter mode) control for FPGA
 *
 */
typedef struct{
	DSP_INT     start;           /**<  0* Initiate =WO */
	DSP_INT     stop;            /**<  1* Cancel   =WO */
	DSP_IINT    gpio_direction_bits;  /**<  2* GPIO direct bits (0=input, 1=output) =WO */
	DSP_IINT    gpio_data_in;    /**<  3* GPIO Data (16 bit) care only about in-bits  =RO */
	DSP_IINT    gpio_data_out;   /**<  4* GPIO Data (16 bit) care only about out-bits =WO */
	DSP_UINT    gatetime_l_0;    /**<  5* Gatetime 0 lower 16 bits in dataprocess cycle units =RW */
	DSP_UINT    gatetime_h_0;    /**<  6* Gatetime 0 upper 16 bits */
	DSP_UINT    gatetime_1;      /**<  7* Gatetime 1 only 16 bits (<800ms max @ 75kHz data process) */
        DSP_ULONG   count_0;         /**<  8* most recent count 0 -- 32bit */
        DSP_ULONG   count_1;         /**< 10* most recent count 1 -- 32bit */
        DSP_ULONG   peak_count_0;    /**< 12* peak count 0 -- 32bit */
        DSP_ULONG   peak_count_1;    /**< 14* peak count 1 -- 32bit */
        DSP_ULONG   peak_holdtime;   /**< 16* *** not used yet ***=> reset via write 0 on peak counts -- 32bit */
	DSP_INT     pflg;            /**< 18* rate-meter mode process active flag =RO */
} CR_GENERIC_IO;
#define MAX_WRITE_CR_GENERIC_IO 8

/** Recorder / PACscope tool */
#define MAX_WRITE_RECORDER 7
typedef struct{
	DSP_LONG          pSignal1;        /**< 0 pointer to Signal1 */
	DSP_LONG          pSignal2;        /**< 2 pointer to Signal1 */
	volatile DSP_LONG blcklen16;       /**< 4 Max: (Signalx size * 2) - 1  (8191) */
	volatile DSP_LONG blcklen32;       /**< 6 Max: Signalx size - 1 (4095) */
	DSP_INT           pad;             /**< */
	DSP_INT           pflg;            /**< 8 recorder process flag -- can be externally set. 0=OFF. Bit 1=>16bit rec, 2=>32bit rec */
} RECORDER;

#if 0
/** DUMMY Control -- Template Only */
#define MAX_WRITE_DUMMYCTRL 3
typedef struct{
	DSP_INT     start;           /**< Initiate =WO */
	DSP_INT     stop;            /**< Cancel   =WO */
	DSP_INT     dummyparameter;  /**< ... =WR */
	DSP_INT     pflg;            /**< process active flag =RO */
} DUMMYCTRL;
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
	DSP_INT out[8];
	DSP_INT in[8];
	DSP_ULONG dsptime;
/**  ----------------------- FPGA extended and gated counter[2] -- auto gated on sampling speed/point interval */
	DSP_ULONG counter[2];    /** [] counts */
	DSP_ULONG gate_time[2];  /** [] number of summing cycles */
} ANALOG_VALUES;
#define START_WRITE_ANALOG 0
#define MAX_WRITE_ANALOG 8


#endif
