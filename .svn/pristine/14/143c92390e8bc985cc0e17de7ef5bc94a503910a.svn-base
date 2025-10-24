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

/*
 * Important Notice:
 * ===================================================================
 * THIS FILES HAS TO BE IDENTICAL WITH THE CORESPONDING
 * SRANGER-DSP-SOFT SOURCE FILE (same name) AND/OR OTHER WAY ROUND!!
 * ===================================================================
 */

/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

#ifndef __FB_THX_DATAEXCHANGE_H
#define __FB_THX_DATAEXCHANGE_H

#define FB_THX_MAGIC_ADR 0x4000 /* Magic struct is at this fixed addess in external SRAM */
#define FB_THX_MAGIC     0xEE01
#define FB_THX_FEATURES  "Dolby Thx"

// these are checked/compared with the Gxsm-build and must match!
// -- otherwise you exactly need to know/be sure what you are doing --
// -- odd things like changed data structures, etc.., could break data transfer --
#define FB_THX_SOFT_ID   0x1003 /* FB_THX sofware id */
#define FB_THX_VERSION   0x0002 /* FB_THX main Version, BCD: 00.00 */
#define FB_THX_DATE_YEAR 0x2003 /* Date: Year, BCD */
#define FB_THX_DATE_MMDD 0x0501 /* Date: Month/Day, BCD */


typedef short DSP_INT;
typedef unsigned short DSP_UINT;
typedef long DSP_LONG;
typedef unsigned long DSP_ULONG;

/*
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

#define MAX_WRITE_MAGIC_DATA_LOCATIONS 0
typedef struct {
	DSP_UINT magic;         /* 0: Magic Number to validate entry =RO */
	DSP_UINT version;       /* 1: SPM soft verion, BCD =RO */
	DSP_UINT year,mmdd;     /* 2: year, date, BCD =RO */
	DSP_UINT dsp_soft_id;   /* 4: Unique SRanger DSP software ID =RO */
	DSP_UINT statemachine;  /* 5: Address of statemachine struct =RO */
	DSP_UINT AIC_in;        /* 6: AIC in buffer =RO */
	DSP_UINT AIC_out;       /* 7: AIC out buffer =RO */
	DSP_UINT AIC_reg;       /* 8: AIC register (AIC control struct) =RO */
	/* -------------------- basic magic data set ends ----------------------- */
	DSP_UINT space[1];      /*  9: fill */
	DSP_UINT FIR_sur;       /* 10: FIR Parameter: surround */
	DSP_UINT sur_exp;       /* 11: FIR Parameter: -- sur exp */
	DSP_UINT FIR_center;    /* 12: FIR Parameter: center -- */
	DSP_UINT dyn_comp;      /* 13: FIR Parameter: -- dyn comp param */
	DSP_UINT FIR_left;      /* 14: FIR Parameter: letf */
	DSP_UINT FIR_right;     /* 15: FIR Parameter: right */
	DSP_UINT right_delayline;
	DSP_UINT left_delayline;
	DSP_UINT dummy;         /* Address of xxx struct =RO */
} MAGIC_DATA_LOCATIONS;

/* 
 * definitions used for statemaschine controls 
 * ==================================================
 */

#define MD_READY        0x0001  /* Ready, no idle task is running */
#define MD_BUSY         0x8000  /* Ready, no idle task is running */
#define MD_BLK          0x0002  /* Blinking indicator - DSPs heartbeat */
#define MD_PROCESS      0x0004  /* Process Data */
#define MD_AIC_RECONFIG 0x0008  /* Request AIC Reconfig */
#define MD_OFFSETCOMP   0x0010  /* Offset Compensation on */

#define MAX_WRITE_STATEMACHINE 2
typedef struct {
        DSP_UINT set_mode;      /* mode change request: set bits =WO */
        DSP_UINT clr_mode;      /* mode change request: clear bits =WO */
        DSP_UINT mode;          /* current state =RO */
        DSP_UINT last_mode;     /* last state =RO */
        DSP_ULONG BLK_count;    /* DSP counter, incremented in dataprocess =RO */
        DSP_ULONG BLK_Ncount;   /* divider to get 1/10 sec =RO */
        DSP_ULONG DSP_time;     /* DSP time in 1/10sec =RO */
        DSP_INT DSP_tens;       /* counter to derive 1Hz heart beat =RO */
        DSP_INT DataProcessTime;/* time spend in dataprocess -- performance indicator =RO */
        DSP_INT IdleTime;       /* time spend not in dataprocess -- performance indicator =RO */
        DSP_INT DataProcessMode;/* Mode of data processing =RO */
} STATEMACHINE;

/* Delay Line Length and Mask for ring buffer */
#define DELAYLINE_LENGTH 2048
#define DELAYLINE_MASK   2047

/* FIR parameter struct */
#define NUM_TAPS 7
typedef struct {
		DSP_INT delay[NUM_TAPS];
		DSP_INT gain[NUM_TAPS];
} FIR_PARAMETER;



#endif
