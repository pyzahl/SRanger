/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */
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


#ifndef __MAIN_DATAEXCHANGE_H
#define __MAIN_DATAEXCHANGE_H

/** DSP-Soft Identification */

#ifdef MK2_RTE_MAGIC_ADR
#undef MK2_RTE_MAGIC_ADR
#endif

#define MK2_RTE_MAGIC_ADR  0x5000    /**< Magic struct is at this fixed addess in external SRAM */
#define MK2_RTE_MAGIC_NONE 0xE000   /* MK2 RTE no analog setup */
#define MK2_RTE_MAGIC_A810 0xEE12   /* MK2 RTE with A180 @ 150kHz */
#define MK2_RTE_MAGIC_A16  0xEE13   /* MK2 RTE with A16  @ 25.47554kHz */

#define NULL ((void *) 0)

// these are checked/compared with the Gxsm-build and must match!
// -- otherwise you exactly need to know/be sure what you are doing --
// -- odd things like changed data structures, etc.., could break data transfer --
#define EXAMPLE_SOFT_ID   0x1002 /* EXAMPLE sofware id */
#define EXAMPLE_VERSION   0x0001 /* EXAMPLE main Version, BCD: 00.00 */
#define EXAMPLE_DATE_YEAR 0x2020 /* Date: Year, BCD */
#define EXAMPLE_DATE_MMDD 0x1212 /* Date: Month/Day, BCD */



// use DSP_CC for DSP CC, not if used for GXSM SRanger_HwI include file!
// ==> now defined at compile time via Makefile CC option -DDSP_CC
// #define DSP_CC

#ifdef DSP_CC
typedef unsigned char DSP_UINT8;
typedef short DSP_INT;
typedef int   DSP_IINT;
typedef unsigned short DSP_UINT;
typedef long DSP_LONG;
typedef unsigned long DSP_ULONG;
typedef short           DSP_INT16; // data - MK2 native is "int", same as "short"
typedef unsigned short  DSP_UINT16;
typedef long            DSP_INT32;
typedef unsigned long   DSP_UINT32;
#else
typedef gint16  DSP_INT;
typedef guint16 DSP_IINT;
typedef guint16 DSP_UINT;
typedef gint32  DSP_LONG;
typedef guint32 DSP_ULONG;
typedef gint16   DSP_INT16;
typedef guint16  DSP_UINT16;
typedef gint32   DSP_INT32;
typedef guint32  DSP_UINT32;
#endif

#ifdef DSP_CC
# define PROBE_VECTOR_P  PROBE_VECTOR*  
# define DSP_INT_P       DSP_INT*
# define DSP_LONG_P      DSP_LONG*
# define DSP_INT16_P     DSP_INT16*
# define DSP_INT32_P     DSP_INT32*
#else
# define PROBE_VECTOR_P  DSP_UINT
# define DSP_INT_P       DSP_UINT
# define DSP_LONG_P      DSP_UINT
# define DSP_INT16_P     DSP_UINT
# define DSP_INT32_P     DSP_UINT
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
	DSP_UINT XX1;           /**< 8:  =RO */
	DSP_UINT XX2;           /**< 9:  =RO */
	DSP_UINT analog;        /**< 10: Address of analog struct =RO */
	DSP_UINT z_servo;       /**< 11: Address of ascan struct =RO */
	DSP_UINT m_servo;       /**< 12: Address of move struct =RO */
	DSP_UINT probe;         /**< 13: Address of probe struct =RO */
	DSP_UINT wavegen;       /**< 14: Address of autoapproch struct =RO */
	DSP_UINT datafifo;      /**< 15: Address of datafifo struct =RO */
	DSP_UINT probedatafifo; /**< 16: Address of probe datafifo struct =RO */
	DSP_UINT data_sync_io;  /**< 17: Address of data_sync_io struct =RO */
	DSP_UINT sig_mon;       /**< 18: Address of DFM FUZZY mix control parameter struct =RO */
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

/** Real Time Task Control for Data-Processing (DP) Tasks **/
typedef struct {
        DSP_UINT   process_flag;
        DSP_UINT   missed_count; // RT-taks: missed count, IDeal-task: N executed count
        DSP_UINT32 process_time;
        DSP_UINT32 process_time_peak_now;
} DSP_DP_TASK_CONTROL;

/** Idle Task Control for other less time criticl Idle (ID) Tasks **/
typedef struct {
        DSP_UINT   process_flag;
        DSP_UINT   exec_count; // RT-taks: missed count, IDeal-task: N executed count
        DSP_UINT32 timer_next;
        DSP_UINT32 interval;
} DSP_ID_TASK_CONTROL;

#define NUM_DATA_PROCESSING_TASKS 12
#define NUM_IDLE_TASKS 32 // MUST BE 2^N

/** 
 * definitions used for Generic Servo (=Feedback) control module
 * =================================================================
 **/

typedef struct {
	DSP_INT32   cp;              /**< servo CP =RW */
	DSP_INT32   ci;              /**< servo CI =RW */
	DSP_INT32   setpoint;        /**< servo setpoint =RW ** optional for stand alone servo */
	DSP_INT32_P input;           /**< servo input =RW -- must be Q23 aligned */
	DSP_INT32   delta;           /**< servo delta =RO */
	DSP_INT32   i_sum;           /**< servo intergrator =RO */
	DSP_INT32   control;         /**< servo control output =RO */
	DSP_INT32   neg_control;     /**< servo -control output =RO */
	DSP_INT32   watch;           /**< servo activity watch flag */
} SERVO;
#define MAX_WRITE_SERVO (2*4)

/**
 * Main DSP Statemachine Control Structure
 */

typedef struct {
	DSP_UINT set_mode;      /**< mode change request: set bits =WO */
	DSP_UINT clr_mode;      /**< mode change request: clear bits =WO */
	DSP_UINT mode;          /**< current state =RO */
	DSP_UINT last_mode;     /**< last state =RO */

	DSP_UINT   DSP_seconds;   /**< 14 60 second down counter =RO */
	DSP_UINT   DSP_minutes;   /**< 10 1min counter  =RO */
        DSP_UINT32 DSP_count_seconds;    /**< 8  1s counter =RO */
	DSP_UINT32 DSP_time;      /**< 12 DSP time 150kHz ticks =RO */

	DSP_UINT32 DataProcessTime;/**< 16 time spend in dataprocess -- performance indicator =RO */
	DSP_UINT32 DataProcessReentryTime; /**< 18time spend not in dataprocess -- performance indicator =RO */
	DSP_UINT32 DataProcessReentryPeak; /**< 20 time spend in dataprocess, peak -- performance indicator =RO */
	DSP_UINT32 IdleTime_Peak;  /**< 22 time spend not in dataprocess, peak -- performance indicator =RO */

        DSP_DP_TASK_CONTROL dp_task_control[NUM_DATA_PROCESSING_TASKS+1];
        DSP_ID_TASK_CONTROL id_task_control[NUM_IDLE_TASKS];
        DSP_UINT32 DP_max_time_until_abort; 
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


/** signals monitor */
#define NUM_MONITOR_SIGNALS 30
#define MAX_WRITE_SIGNAL_MONITOR (2*(4+NUM_MONITOR_SIGNALS))
typedef struct{
	DSP_INT32     mindex;           /**< monitor signal index to be set to adress by signald_id -- 0...NUM_MONITOR_SIGNALS-1, or any valid MODULE_SIGNAL_ID.  -1: ready/no action =WO */
	DSP_INT32     signal_id;        /**< valid signal identification -- 0...#siganls configured in signal list OR set this to -1 to query signal at mindex  =WO */
	DSP_INT32_P   act_address_input_set;  /**RO (W=0 OK)  verification of actual action taken -- actual input addresss of pointer manipulated =WO */
	DSP_INT32_P   act_address_signal;     /**RO (W=0 OK)  verification of actual signal address configure for input =WO */
	DSP_INT32_P   signal_p[NUM_MONITOR_SIGNALS];  /**< Monitor Signal Pointers */
	DSP_INT32     signal[NUM_MONITOR_SIGNALS];    /**< Monitor Signal Data */
	DSP_INT32     pflg;            /**< process active flag =RO */
} SIGNAL_MONITOR;

/* define signal management header only */
typedef struct{
	DSP_INT32     mindex;           /**< monitor signal index to be set to adress by signald_id -- 0...NUM_MONITOR_SIGNALS-1, or any valid MODULE_SIGNAL_ID.  -1: ready/no action =WO */
	DSP_INT32     signal_id;        /**< valid signal identification -- 0...#siganls configured in signal list OR set this to -1 to query signal at mindex  =WO */
	DSP_INT32_P   act_address_input_set;  /**RO (W=0 OK)  verification of actual action taken -- actual input addresss of pointer manipulated =WO */
	DSP_INT32_P   act_address_signal;     /**RO (W=0 OK)  verification of actual signal address configure for input =WO */
} SIGNAL_MANAGE;	


// generic signal output mixer module
typedef struct{
        DSP_INT32_P  p;                /** data for out request for OUT[0..7], like bias/motor updates */
        DSP_INT32_P  add_a_p;          /** add data A to OUT[0..7]  */
        DSP_INT32_P  sub_b_p;          /** sub data B from OUT[0..7] */
        DSP_INT32_P  smac_a_fac_q15_p; /** SMAC: multiply A fac q15 and sat add data on OUT[0..7] -- SMAC mode if this ptr NON-ZERO */
        DSP_INT32_P  smac_b_fac_q15_p; /** SMAC: multiply B fac q15 and sat add data on OUT[0..7] -- SMAC mode if this ptr NON-ZERO */
        DSP_UINT     pad;
	DSP_INT32    s;                /** final out data in full 32bit before HR out */
} OUT_MIXER;
// SIZE: 16b

/** Control, Analog and Counter management Module  */
typedef struct{
        DSP_INT32    out_value[8];
        DSP_INT32    in_value[8];
/**  --- controls, generated, constant signals **/
	DSP_INT32    vnull;     /**< ==0 **/
	DSP_INT32    noise;     /**< ==0 **/
/**  --- DA out processing **/
	OUT_MIXER    out[14];       /** size: 14 x 16b output module for each channel 0..7 and 8,9..14 mappings for wave-channels */
	DSP_INT32    wave[6];       /** wave[X/Y/...] signals for mapping (coarse motion/mover/etc. ) */
/**  --- AD input mirror 32bit **/
        DSP_INT32    in[8];         /** HR data IN[0..7] (Q15.16) after IIR processing, there used as Q15.0 */
        DSP_INT32_P  diff_in_p[4];  /** ==ptr to analog.vnull or pointer in[0..7] data to be subtracted from channel to create up to 4 digital differential in
puts like [0-4], [1-5], [2-6], [3-7] **/
/**  --- BiQuads data ---- */
        DSP_INT32    in_x[2][8], in_y[2][8]; // filtered IN[i] value "y" is in analog.in_y[0][i]
        DSP_INT32    in_bq_coef[5][8];       // ** BiQuad Coefs [b0,b1,b2,a1,a2] in Q16
                                             // ** y[n] = b 0 x[n] + b 1 x[n − 1] + b 2 x[n − 2] − a 1 y[n − 1] − a 2 y[n − 2] 
/**  ----------------------- FPGA extended and gated counter[2] -- auto gated on sampling speed/point interval */
        DSP_INT32    counter[2];    /** [] counts */
        DSP_INT32    gate_time[2];  /** [] number of summing cycles */
	DSP_INT32    debug[8];      /** scratch variabel space */
} ANALOG_VALUES;
#define MAX_WRITE_ANALOG_CONTROL (2*2)
#define MAX_WRITE_ANALOG_FULL (2*(2+8*5+1))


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
	DSP_LONG    n;             /**< 0: number of steps to do =WR */
	DSP_LONG    dnx;           /**< 2: distance of samples in steps =WR */
	DSP_LONG    srcs;          /**< 4: SRCS source channel coding =WR */
	DSP_LONG    options;       /**< 6: Options, Dig IO, ... not yet all defined =WR */
	DSP_UINT    ptr_fb;        /**< 8: optional pointer to new feedback data struct first 3 values of SPM_PI_FEEDBACK =WR */
	DSP_UINT    repetitions;   /**< 9: numer of repetitions =WR */
	DSP_UINT    i,j;           /**<10,11: loop counter(s) =RO/Zero */
	DSP_INT     ptr_next;      /**<12: next vector (relative to VPC) until --rep_index > 0 and ptr_next != 0 =WR */
        DSP_INT     ptr_final;     /**<13: next vector (relative to VPC), =1 for next Vector in VP, if 0, probe is done =WR */
	DSP_LONG    f_du;          /**<14: U (bias) stepwidth (32bit) =WR */
	DSP_LONG    f_dx;          /**<16: X stepwidth (32bit) =WR */
	DSP_LONG    f_dy;          /**<18: Y stepwidth (32bit) =WR */
	DSP_LONG    f_dz;          /**<20: Z stepwidth (32bit) =WR */
	DSP_LONG    f_dx0;         /**<22: X0 (offset) stepwidth (32bit) =WR */
	DSP_LONG    f_dy0;         /**<24: Y0 (offset) stepwidth (32bit) =WR */
	DSP_LONG    f_dphi;        /**<26: Phase stepwidth (32bit) +/-15.16Degree =WR */
} PROBE_VECTOR;
#define SIZE_OF_PROBE_VECTOR 28

/**
 * Vector Probe control structure
 */
typedef struct{
	DSP_INT     start;           /**<0: Initiate Probe =WO */
	DSP_INT     stop;            /**<1: Cancel Probe =WO */
	DSP_INT     LIM_up, LIM_dn;  /**<2,3: limiter value upper, lower =WR */
	DSP_INT     AC_amp;          /**<4: digi LockIn: Amplitude -- digi LockIn used if amp>0 =WR */
	DSP_INT     AC_frq;          /**<5: digi LockIn: Frq. =WR */
	DSP_INT     AC_phaseA;       /**<6: digi LockIn: Phase A =WR */
	DSP_INT     AC_phaseB;       /**<7: digi LockIn: Phase B =WR */
	DSP_INT     AC_nAve;         /**<8: digi LockIn: #Averages =WR */
	DSP_INT     AC_ix;           /**<9: digi LockIn: index =RO/Zero */
	DSP_LONG    time;            /**<10: probe time in loops =RO */
	DSP_LONG    Upos;    	     /**<12: current "X" (probe) value =RO */
	DSP_LONG    Zpos;    	     /**<14: current "X" (probe) value =WR */
	DSP_LONG    LockIn_0;  	     /**<16: last LockIn 0 order result (avg. src) =RO */
	DSP_LONG    LockIn_1stA;     /**<18: last LockIn 1st order result =RO */
	DSP_LONG    LockIn_1stB;     /**<20: last LockIn 1st order result =RO */
	DSP_LONG    LockIn_2ndA;     /**<22: last LockIn 2nd order result =RO */
	DSP_LONG    LockIn_2ndB;     /**<24: last LockIn 2nd order result =RO */
	DSP_UINT    LockInRefSinTabA; /**< Address of phase shifted sin reference table =RW */
	DSP_INT     LockInRefSinLenA; /**< Length of RefTab =RO */
	DSP_UINT    LockInRefSinTabB; /**< Address of phase shifted sin reference table =RW */
	DSP_INT     LockInRefSinLenB; /**< Length of RefTab =RO */
	PROBE_VECTOR_P vector_head;  /**< pointer to head of list of probe vectors =RO/SET */
	PROBE_VECTOR_P vector;       /**< pointer to head of list of probe vectors =RO/SET */
	DSP_LONG    ix, iix;         /**< counters =RO */
	DSP_INT     lix, dum;        /**< flags for limiter  =RO */
	DSP_INT     state;           /**< current probe state =RO */
	DSP_INT     pflg;            /**< process active flag =RO */
} PROBE;
#define MAX_WRITE_PROBE 14

/** Wave Generator Parameters */
typedef struct{
	DSP_INT       start;           /**<0 Initiate =WO */
	DSP_INT       stop;            /**<1 Cancel   =WO */
	DSP_UINT32    max_wave_cycles; /**<3 max number of repetitions */
	DSP_INT       wave_length;     /**<4 total number of samples per wave cycle for all channels (must be multipe of n_waves_channels)  */
	DSP_INT       n_wave_channels; /**<5 number of wave form channel to play simulatneously (1 to max 6)*/
	DSP_UINT32    wave_speed;      /**<6 number of samples per wave cycle */
	DSP_INT       channel_mapping[6]; /** 8,9,10,11,12,13 -- may include the flag "ch | AAP_MOVER_SIGNAL_ADD"  */
	DSP_INT       axis;            /**<14 axis id (0,1,2) for optional step count */
	DSP_INT       dir;             /**<15 direction for count +/-1 */
 	DSP_INT       sample_count;        /**< "time axis" */
        DSP_INT       dumdum;
 	DSP_UINT32    cycle_count;        /**< "time axis" */
	DSP_INT32     count_axis[3];   /**< */
	DSP_INT       pflg;            /**< process active flag =RO */
} WAVEGEN;
#define MAX_WRITE_WAVEGEN (16)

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
	DSP_INT           start;           /**< 0* Initiate =WO */
	DSP_INT           stop;            /**< 1* Cancel   =WO */
        DSP_INT32         dec_sum[4];      /**< 2 4 6 8 */
	DSP_UINT16        deci;            /**< 10 decimation index */
	DSP_UINT16        pad1;            /**< 11*/
	DSP_INT32_P       pSignal1;        /**< 12 pointer to Signal1 */
	DSP_INT32_P       pSignal2;        /**< 14 pointer to Signal1 */
	DSP_INT32         blcklen16;       /**< 16 Max: (Signalx size * 2) - 1  (8191) */
	DSP_INT32         blcklen32;       /**< 18 Max: Signalx size - 1 (4095) */
        DSP_INT           dec_val[4];      /**< 20,21,22,23 */
	DSP_INT           pflg;            /**< 24 recorder process flag -- can be externally set. 0=OFF. Bit 1=>16bit rec, 2=>32bit rec */
        DSP_INT           ring_buffer[2][4096];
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

#endif

