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

/*  
 *  Signal Ranger MK2 DSP board, designed by B.Paillard 
 *  Memorylayout and special regions
 */
#define SRANGER_MK2_ONCHIP_MEM_LENGTH 0x4000

/* DSP internal use only */
#define SRANGER_MK2_RESERVED_MEM_START 0x0000
#define SRANGER_MK2_RESERVED_MEM_END   0x00ff

/* HPI accessible DSP memory region on SRanger */
#define SRANGER_MK2_LEVEL1_MEM_START 0x0080
#define SRANGER_MK2_LEVEL1_MEM_END   0x3fff
#define SRANGER_MK2_LEVEL1_MEM_LENGTH ((SRANGER_MK2_LEVEL1_MEM_END) - (SRANGER_MK2_LEVEL1_MEM_START))

/* Kernel reserved area and MBOX */
#define SRANGER_MK2_KERNEL_RESERVED_START 0x0200
#define SRANGER_MK2_KERNEL_RESERVED_END   0x07ff
#define SRANGER_MK2_KERNEL_MBOX_START     0x0200
#define SRANGER_MK2_KERNEL_MBOX_END       0x040f

#define SRANGER_MK2_DARAM_START           0x000800
#define SRANGER_MK2_DARAM_END             0x00FFFF

/* Off Chip memory */
#define SRANGER_MK2_OFFCHIP_MEM_START     0x010000
#define SRANGER_MK2_OFFCHIP_MEM_END       0x3FFFFF
#define SRANGER_MK2_OFFCHIP_MEM_LENGTH    ((SRANGER_MK2_OFFCHIP_MEM_END) - (SRANGER_MK2_OFFCHIP_MEM_START))

/* IO space */
#define SRANGER_MK2_FLASH_START           0x800000
#define SRANGER_MK2_FLASH_END             0x9FFFFF

#define SRANGER_MK2_FPGA_START            0xC00000
#define SRANGER_MK2_FPGA_END              0xFFFFFF

#define SRANGER_MK2_PERI_START            0x000000
#define SRANGER_MK2_PERI_END              0x00A020
#define SRANGER_MK2_PERI_FREE_UNTIL       0x00FFFF

