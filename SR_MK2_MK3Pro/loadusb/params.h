/* Gxsm - Gnome X Scanning Microscopy Project
 * universal STM/AFM/SARLS/SPALEED/... controlling and
 * data analysis software
 *
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home: http://gxsm.sf.net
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

/****************************************************************************/
/*  PARAMS.H  - Target dependent parameters for the C54/C5502               */
/****************************************************************************/
typedef unsigned short  T_ADDR;          /* TYPE FOR TARGET ADDRESS          */
typedef unsigned short  T_DATA;          /* TYPE FOR TARGET DATA WORD        */
typedef unsigned short  T_SIZE;          /* TYPE FOR CINIT SIZE FIELD        */
typedef unsigned short  T_INSTRUCT;      /* TYPE FOR INSTRUCTION OPCODE      */

 //#define PARAM_CONF_TARGET "TMS320CC3xx, MAGIC 0x0093"
#define PARAM_CONF_TARGET "TMS320C54/C55xx, MAGIC 0x00C2"
//#define MAGIC 0x93                      /* Magic number for C30             */
#define MAGIC 0x00C2                      /* Magic number for C5402           */

#define LOCTOBYTE(x)   ((x)<<0)         /* C55xx word addrs to byte addrs     */
#define BYTETOLOC(x)   ((x)>>0)         /* byte addrs to word addrs         */
#define BIT_OFFSET(a)  (0)              /* BIT OFFSET OF ADDR WITHIN BYTE   */

#ifdef OTIS
#define LOADBUFSIZE   (TRG_MAX_MBLK/8)  /* USE OTIS BUFFER SIZE             */
#else
#define LOADBUFSIZE   0x0FF8            /* 4K-8 BUFFER FOR LOADING DATA     */
#endif

#define LOADWORDSIZE  2                 /* MINIMUM DIVISOR OF LOAD SIZE     */
#define CINIT         ".cinit"          /* NAME OF CINIT SECTION            */
#define INIT_ALIGN    1                 /* ALIGNMENT OF CINIT RECORDS       */
#define INIT_WSIZE    2                 /* SIZE IN BYTES OF INIT DATA ITEMS */
