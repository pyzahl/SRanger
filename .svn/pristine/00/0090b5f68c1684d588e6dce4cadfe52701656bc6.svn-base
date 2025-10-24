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

/******************************************************************************/
/* CLOAD.H - Header file for Generic COFF Loader     Version 2.9 5/90         */
/* Note:                                   updated for COFF2 by PZ 12/09/2002 */
/******************************************************************************/

/*----------------------------------------------------------------------------*/
/* THIS MACRO IS USED TO FACILIATE ACCESS TO THE SECTION HEADERS              */
/*----------------------------------------------------------------------------*/
#define SECT_HDR(i) ((SCNHDR *)(sect_hdrs + (i) * SCNHSZ))

/*----------------------------------------------------------------------------*/
/* VARIABLES SET BY THE APPLICATION.                                          */
/*----------------------------------------------------------------------------*/
extern FILE   *fin;                  /* COFF INPUT FILE                       */
extern gint32     verbose;              /* PRINT PROGRESS INFO                   */
extern gint32     need_data;            /* READ IN RAW DATA                      */
extern gint32     need_symbols;         /* READ IN SYMBOL TABLE                  */
extern gint32     clear_bss;            /* CLEAR BSS SECTION                     */

/*----------------------------------------------------------------------------*/
/* VARIABLES SET BY THE LOADER.                                               */
/*----------------------------------------------------------------------------*/
extern FILHDR  file_hdr;             /* FILE HEADER STRUCTURE                 */
extern AOUTHDR o_filehdr;            /* OPTIONAL (A.OUT) FILE HEADER          */
extern T_ADDR  entry_point;          /* ENTRY POINT OF MODULE                 */
extern T_ADDR  reloc_amount[];       /* AMOUNT OF RELOCATION PER SECTION      */
extern char   *sect_hdrs;            /* ARRAY OF SECTION HEADERS              */
extern char   *str_buf;              /* STRING TABLE                          */
extern gint32     n_sections;           /* NUMBER OF SECTIONS IN THE FILE        */
extern gint32     big_e_target;         /* OBJECT DATA IS STORED MSB FIRST       */
extern gint32     curr_sect;            /* INDEX OF SECTION CURRENTLY LOADING    */
extern gint32     load_err;             /* ERROR CODE RETURNED IF LOADER FAILS   */

/*----------------------------------------------------------------------------*/
/* LOADER FUNCTIONS.                                                          */
/*----------------------------------------------------------------------------*/
gint32       cload(void);	     /* MAIN DRIVER FOR COFF LOADER	      */
gint32           cload_headers();       /* LOAD FILE AND SECTION HEADERS         */
gint32           cload_data();          /* LOAD RAW DATA FROM FILE               */ 
gint32           cload_sect_data();     /* LOAD DATA FROM ONE SECTION            */
gint32           cload_cinit();         /* PROCESS BUFFER OF C INITIALIZATION    */
gint32           cload_symbols();       /* LOAD AND PROCESS COFF SYMBOL TABLE    */
gint32           sym_read();            /* READ, RELOCATE, AND SWAP A SYMBOL     */
char         *sym_name();            /* RETURN REAL NAME OF A SYMBOL          */
gint32           reloc_add();           /* ADD SYMBOL TO RELOC SYMBOL TABLE      */
gint32           relocate();            /* PERFORM A RELOCATION PATCH            */
gint32           reloc_read();          /* READ AND SWAP A RELOC ENTRY           */
gint32           reloc_size();          /* RETURN SIZE IN BYTES OF RELOC FIELD   */
gint32           reloc_sym();           /* LOOKUP A SYMBOL IN THE RELOC SYMTAB   */
guint32       unpack();              /* EXTRACT RELOC FIELD FROM DATA         */
void          repack();              /* INSERT RELOCATED FIELD INTO DATA      */
gint32           cload_lineno();        /* READ AND RELOCATE LINENO ENTRIES      */
void          swap4byte();           /* BYTE-SWAP A 32-BIT VALUE              */
void          swap2byte();           /* BYTE-SWAP A 16-BIT VALUE              */

/*----------------------------------------------------------------------------*/
/* EXTERNAL FUNCTIONS (DEFINED BY APPLICATION).                               */
/*----------------------------------------------------------------------------*/
gint32           set_reloc_amount();    /* DETERMINE RELOCATION FOR ALL SECTIONS */
gint32           mem_write (unsigned char *buffer0, gint32 nbytes, T_ADDR addr, gint32 page);
/* WRITE TO TARGET MEMORY                */
gint32           mem_fill();            /* FILLS MEMORY WITH VALUE: OTIS ONLY    */
void          lookup_sym();          /* LOOKUP AN UNDEFINED SYMBOL AND DEF IT */
gint32           load_syms();           /* BUILD THE SYMBOL TABLE                */
void         *myalloc(), *mralloc(); /* MEMORY ALLOCATION FUNCTIONS           */
void          load_msg();            /* WRITE OUT LOADER DEBUG INFO           */
gint32           loader();              /* DOWNLOAD PROGRAM TO ACCESS ONCHIP RAM */

/*----------------------------------------------------------------------------*/
/* ERROR CODES                                                                */
/*----------------------------------------------------------------------------*/
#define E_FILE      1                /* ERROR READING COFF FILE               */
#define E_FILE_H1   10               /* ERROR READING COFF FILE HEADER1       */
#define E_FILE_H2   11               /* ERROR READING COFF FILE HEADER2       */
#define E_FILE_H3   12               /* ERROR READING COFF FILE HEADER3       */
#define E_FILE_H4   13               /* ERROR READING COFF FILE HEADER4       */
#define E_FILE_D1   20               /* ERROR READING COFF FILE DATA1         */
#define E_FILE_D2   21               /* ERROR READING COFF FILE DATA2         */
#define E_FILE_D3   22               /* ERROR READING COFF FILE DATA3         */
#define E_FILE_S1   30               /* ERROR READING COFF FILE SYM1          */
#define E_FILE_S2   31               /* ERROR READING COFF FILE SYM2          */
#define E_FILE_S3   32               /* ERROR READING COFF FILE SYM3          */
#define E_FILE_R1   40               /* ERROR READING COFF FILE RELOC1        */
#define E_MAGIC     2                /* WRONG MAGIC NUMBER                    */
#define E_RELOC     3                /* FILE IS NOT RELOCATABLE               */
#define E_SYM       4                /* LOAD_SYM RETURNED FALSE               */
#define E_ALLOC     5                /* MYALLOC OR MRALLOC RETURNED FALSE     */
#define E_SETRELOC  6                /* SET_RELOC_AMOUNT RETURNED FALSE       */
#define E_MEMWRITE  7                /* MEM_WRITE RETURNED FALSE              */

