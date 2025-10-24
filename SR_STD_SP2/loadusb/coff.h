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

/**************************************************************************/
/*  COFF.H                                                                */
/*     COFF data structures and related definitions.                      */
/* Note:                                   updated for COFF2 by PZ 12/09/2002 */
/**************************************************************************/

#include <glib.h>


/* COFF1 and COFF2 differing in section headers! */
#define COFF_VERSION_2
#define COFF_VERSION 2

/*------------------------------------------------------------------------*/
/*  COFF FILE HEADER                                                      */
/*------------------------------------------------------------------------*/
struct filehdr
{
   guint16  f_magic;        /* magic number */
   guint16  f_nscns;        /* number of sections */
   gint32   f_timdat;       /* time & date stamp */
   gint32   f_symptr;       /* file pointer to symtab */
   gint32   f_nsyms;        /* number of symtab entries */
   guint16  f_opthdr;       /* sizeof(optional hdr) */
   guint16  f_flags;        /* flags */
   guint16  f_targetid;     /* target id magic, COFF2 only? */
};

/*------------------------------------------------------------------------*/
/*  File header flags                                                     */
/*------------------------------------------------------------------------*/
#define  F_RELFLG   0x01       /* relocation info stripped from file      */
#define  F_EXEC     0x02       /* file is executable (no unresolved refs) */
#define  F_LNNO     0x04       /* line nunbers stripped from file         */
#define  F_LSYMS    0x08       /* local symbols stripped from file        */

/*------------------------------------------------------------------------*/
/*  Target device identification flags (bits 4-7 in file header flags)    */
/*------------------------------------------------------------------------*/
#define  F_VERS0    0x0        /* 0th generation CPU                      */
#define  F_VERS1    0x10       /* 1st generation CPU                      */
#define  F_VERS2    0x20       /* 2nd generation CPU                      */
#define  F_VERS3    0x40       /* 3rd generation CPU                      */
#define  F_VERS4    0x80       /* 4th generation CPU                      */
#define  F_VERSION  (F_VERS1 | F_VERS2 | F_VERS3 | F_VERS4)

/*------------------------------------------------------------------------*/
/*  Target device raw data byte ordering flags (bits 8-9)                 */
/*------------------------------------------------------------------------*/
#define  F_LITTLE   0x100      /* object code is LSB first                */
#define  F_BIG      0x200      /* object code is MSB first                */
#define  F_BYTE_ORDER (F_LITTLE | F_BIG)

#define FILHDR  struct filehdr
#define FILHSZ  sizeof(FILHDR)


/* Fileoffset to optional file header (size of filehdr, without any padding!!!), need it!!! */
#define OPTHDR_START 22
/*------------------------------------------------------------------------*/
/*  OPTIONAL FILE HEADER                                                  */
/*------------------------------------------------------------------------*/
typedef struct aouthdr
{
   gint16    magic;          /* see magic.h                          */
   gint16    vstamp;         /* version stamp                        */
   gint32    tsize;          /* text size in bytes, padded to FW bdry*/
   gint32    dsize;          /* initialized data "  "                */
   gint32    bsize;          /* uninitialized data "   "             */
   gint32    entrypt;        /* entry pt.                            */
   gint32    text_start;     /* base of text used for this file      */
   gint32    data_start;     /* base of data used for this file      */
} AOUTHDR;
#define AOUTSZ     sizeof(AOUTHDR)
#define AOUT1MAGIC 0410


/*------------------------------------------------------------------------*/
/*  COMMON ARCHIVE FILE STRUCTURES                                        */
/*                                                                        */
/*       ARCHIVE File Organization:                                       */
/*       _______________________________________________                  */
/*       |__________ARCHIVE_MAGIC_STRING_______________|                  */
/*       |__________ARCHIVE_FILE_MEMBER_1______________|                  */
/*       |                                             |                  */
/*       |       Archive File Header "ar_hdr"          |                  */
/*       |.............................................|                  */
/*       |       Member Contents                       |                  */
/*       |               1. External symbol directory  |                  */
/*       |               2. Text file                  |                  */
/*       |_____________________________________________|                  */
/*       |________ARCHIVE_FILE_MEMBER_2________________|                  */
/*       |               "ar_hdr"                      |                  */
/*       |.............................................|                  */
/*       |       Member Contents (.o or text file)     |                  */
/*       |_____________________________________________|                  */
/*       |       .               .               .     |                  */
/*       |       .               .               .     |                  */
/*       |       .               .               .     |                  */
/*       |_____________________________________________|                  */
/*       |________ARCHIVE_FILE_MEMBER_n________________|                  */
/*       |               "ar_hdr"                      |                  */
/*       |.............................................|                  */
/*       |               Member Contents               |                  */
/*       |_____________________________________________|                  */
/*                                                                        */
/*------------------------------------------------------------------------*/

#define ARMAG   "!<arch>\n"
#define SARMAG  8
#define ARFMAG  "`\n"

struct ar_hdr           /* archive file member header - printable ascii */
{
   char    ar_name[16];    /* file member name - `/' terminated */
   char    ar_date[12];    /* file member date - decimal */
   char    ar_uid[6];      /* file member user id - decimal */
   char    ar_gid[6];      /* file member group id - decimal */
   char    ar_mode[8];     /* file member mode - octal */
   char    ar_size[10];    /* file member size - decimal */
   char    ar_fmag[2];     /* ARFMAG - string to end header */
};

#define ARHDR struct ar_hdr
#define ARHSZ sizeof(ARHDR)

/*------------------------------------------------------------------------*/
/*  SECTION HEADER                                                        */
/*------------------------------------------------------------------------*/
struct scnhdr_coff1
{
   char     s_name[8];      /* section name */
   gint32   s_paddr;        /* physical address */
   gint32   s_vaddr;        /* virtual address */
   gint32   s_size;         /* section size */
   gint32   s_scnptr;       /* file ptr to raw data for section */
   gint32   s_relptr;       /* file ptr to relocation */
   gint32   s_lnnoptr;      /* file ptr to line numbers */
   guint16  s_nreloc;       /* number of relocation entries */
   guint16  s_nlnno;        /* number of line number entries */
   guint16  s_flags;        /* flags */
   char            s_reserved;     /* reserved byte */
   unsigned char   s_page;         /* memory page id */
};

struct scnhdr_coff2
{
   char      s_name[8];      /* section name */
   gint32    s_paddr;        /* physical address */
   gint32    s_vaddr;        /* virtual address */
   gint32    s_size;         /* section size */
   gint32    s_scnptr;       /* file ptr to raw data for section */
   gint32    s_relptr;       /* file ptr to relocation */
   gint32    s_lnnoptr;      /* file ptr to line numbers */
   guint32   s_nreloc;       /* number of relocation entries */
   guint32   s_nlnno;        /* number of line number entries */
   guint32   s_flags;        /* flags */
   gint16    s_reserved;     /* reserved byte */
   gint16    s_page;         /* memory page id */
};

#ifdef COFF_VERSION_2
#define SCNHDR  struct scnhdr_coff2
#else
#define SCNHDR  struct scnhdr_coff1
#endif

#define SCNHSZ  sizeof(SCNHDR)

/*------------------------------------------------------------------------*/
/* Define constants for names of "special" sections                       */
/*------------------------------------------------------------------------*/
#define _TEXT    ".text"
#define _DATA    ".data"
#define _BSS     ".bss"
#define _REG	 ".reg"
#define _CINIT   ".cinit"

/*------------------------------------------------------------------------*/
/* The low 8 bits of s_flags is used as a section "type"                  */
/*------------------------------------------------------------------------*/
#define STYP_REG    0x00  /* "regular" : allocated, relocated, loaded */
#define STYP_DSECT  0x01  /* "dummy"   : not allocated, relocated, not loaded */
#define STYP_NOLOAD 0x02  /* "noload"  : allocated, relocated, not loaded */
#define STYP_GROUP  0x04  /* "grouped" : formed of input sections */
#define STYP_PAD    0x08  /* "padding" : not allocated, not relocated, loaded */
#define STYP_COPY   0x10  /* "copy"    : used for C init tables - 
                                                not allocated, relocated,
                                                loaded;  reloc & lineno
                                                entries processed normally */
#define STYP_TEXT   0x20   /* section contains text only */
#define STYP_DATA   0x40   /* section contains data only */
#define STYP_BSS    0x80   /* section contains bss only */

/*------------------------------------------------------------------------*/
/* Bits 8-11 specify an alignment.  The alignment is (2 ** x).            */
/*------------------------------------------------------------------------*/
#define ALIGN_DEFAULT      0x100  /* default align flag - target dependent */
#define ALIGN_MASK         0xF00  /* mask for alignment factor             */
#define ALIGN_SIZE(s_flag) (1 << ((s_flag & ALIGN_MASK) >> 8))


/*------------------------------------------------------------------------*/
/*  RELOCATION ENTRIES                                                    */
/*------------------------------------------------------------------------*/
typedef struct reloc
{
   gint32   r_vaddr;        /* (virtual) address of reference */
   gint16   r_symndx;       /* index into symbol table */
   guint16  r_disp;         /* additional bits for address calculation */
   guint16  r_type;         /* relocation type */
} RELOC;

#define RELSZ   10                 /* sizeof(RELOC) */

/*--------------------------------------------------------------------------*/
/*   define all relocation types                                            */
/*--------------------------------------------------------------------------*/
#define R_ABS           0         /* absolute address - no relocation       */
#define R_DIR16         01        /* UNUSED                                 */
#define R_REL16         02        /* UNUSED                                 */
#define R_DIR24         04        /* UNUSED                                 */
#define R_REL24         05        /* 24 bits, direct                        */
#define R_DIR32         06        /* UNUSED                                 */
#define R_RELBYTE      017        /* 8 bits, direct                         */
#define R_RELWORD      020        /* 16 bits, direct                        */
#define R_RELLONG      021        /* 32 bits, direct                        */
#define R_PCRBYTE      022        /* 8 bits, PC-relative                    */
#define R_PCRWORD      023        /* 16 bits, PC-relative                   */
#define R_PCRLONG      024        /* 32 bits, PC-relative                   */
#define R_PCR24        025        /* 24 bits, PC-relative                   */
#define R_OCRLONG      030        /* GSP: 32 bits, one's complement direct  */
#define R_GSPPCR16     031        /* GSP: 16 bits, PC relative (in words)   */
#define R_GSPOPR32     032        /* GSP: 32 bits, direct big-endian        */
#define R_GSPPCA16     033        /* GSP: same as GSPPCR16, but PC constant */
#define R_PARTLS16     040        /* Brahma: 16 bit offset of 24 bit address*/
#define R_PARTMS8      041        /* Brahma: 8 bit page of 24 bit address   */
#define R_PARTLS7      050        /* DSP: 7 bit offset of 16 bit address    */
#define R_PARTMS9      051        /* DSP: 9 bit page of 16 bit address      */
#define R_REL13        052        /* DSP: 13 bits, direct                   */
#define R_SUBSCRIPT    060        /* RR: 8 bit relocatable reg as subscript */
#define R_HIWORD       061	  /* RR: 8 bit relocation. hi byte of word  */


/*------------------------------------------------------------------------*/
/*  LINE NUMBER ENTRIES                                                   */
/*------------------------------------------------------------------------*/
struct lineno
{
   union
   {
      gint32         l_symndx; /* sym index of function name iff l_lnno == 0  */
      gint32         l_paddr;  /* (physical) address of line number */
   }  l_addr;
   guint16  l_lnno;   /* line number */
};

#define LINENO  struct lineno
#define LINESZ  6       /* sizeof(LINENO) */


/*------------------------------------------------------------------------*/
/*  SYMBOL TABLE ENTRIES                                                  */
/*------------------------------------------------------------------------*/

#define  SYMNMLEN   8      /*  Number of characters in a symbol name */
#define  FILNMLEN   14     /*  Number of characters in a file name */
#define  DIMNUM     4      /*  Number of array dimensions in auxiliary entry */

typedef guint16 STYPE;

struct syment
{
    union
    {
       char            _n_name[SYMNMLEN];   /* old COFF version */
       struct
       {
          gint32    _n_zeroes;                /* new == 0 */
          gint32    _n_offset;                /* offset into string table */
       } _n_n;
       guint32      _n_nptr[2];               /* allows for overlaying */
    } _n;

    gint32                  n_value;        /* value of symbol */
    gint16                  n_scnum;        /* section number */
    STYPE                   n_type;         /* type and derived type */
    char                    n_sclass;       /* storage class */
    char                    n_numaux;       /* number of aux. entries */
};

#define n_name          _n._n_name
#define n_nptr          _n._n_nptr[1]
#define n_zeroes        _n._n_n._n_zeroes
#define n_offset        _n._n_n._n_offset

/*------------------------------------------------------------------------*/
/* Relocatable symbols have a section number of the                       */
/* section in which they are defined.  Otherwise, section                 */
/* numbers have the following meanings:                                   */
/*------------------------------------------------------------------------*/
#define  N_UNDEF  0                     /* undefined symbol */
#define  N_ABS    -1                    /* value of symbol is absolute */
#define  N_DEBUG  -2                    /* special debugging symbol  */


/*------------------------------------------------------------------------*/
/*   STORAGE CLASSES                                                      */
/*------------------------------------------------------------------------*/
#define  C_EFCN          -1    /* physical end of function */
#define  C_NULL          0
#define  C_AUTO          1     /* automatic variable */
#define  C_EXT           2     /* external definition */
#define  C_STAT          3     /* static */
#define  C_REG           4     /* register variable */
#define  C_EXTREF        5     /* external declaration (ref) */
#define  C_LABEL         6     /* label */
#define  C_ULABEL        7     /* undefined label */
#define  C_MOS           8     /* member of structure */
#define  C_ARG           9     /* function argument */
#define  C_STRTAG        10    /* structure tag */
#define  C_MOU           11    /* member of union */
#define  C_UNTAG         12    /* union tag */
#define  C_TPDEF         13    /* type definition */
#define  C_USTATIC       14    /* undefined static */
#define  C_ENTAG         15    /* enumeration tag */
#define  C_MOE           16    /* member of enumeration */
#define  C_REGPARM       17    /* register parameter */
#define  C_FIELD         18    /* bit field */

#define  C_BLOCK         100   /* ".bb" or ".eb" */
#define  C_FCN           101   /* ".bf" or ".ef" */
#define  C_EOS           102   /* end of structure */
#define  C_FILE          103   /* file name */
#define  C_LINE          104   /* dummy sclass for line number entry */
#define  C_ALIAS         105   /* duplicate tag */
#define  C_HIDDEN        106   /* special storage class for external */
                               /* symbols in dmert public libraries  */

/*------------------------------------------------------------------------*/
/* The fundamental type of a symbol packed into the low                   */
/* 4 bits of the word.                                                    */
/*------------------------------------------------------------------------*/
#define  T_NULL     0          /* no type info */
#define  T_VOID     0          /* no type info */
#define  T_ARG      1          /* function argument (only used by compiler) */
#define  T_CHAR     2          /* character */
#define  T_SHORT    3          /* gint16 integer */
#define  T_INT      4          /* integer */
#define  T_LONG     5          /* gint32 integer */
#define  T_FLOAT    6          /* floating point */
#define  T_DOUBLE   7          /* double word */
#define  T_STRUCT   8          /* structure  */
#define  T_UNION    9          /* union  */
#define  T_ENUM     10         /* enumeration  */
#define  T_MOE      11         /* member of enumeration */
#define  T_UCHAR    12         /* unsigned character */
#define  T_USHORT   13         /* guint16 */
#define  T_UINT     14         /* unsigned integer */
#define  T_ULONG    15         /* guint32 */

/*------------------------------------------------------------------------*/
/* derived types are:                                                     */
/*------------------------------------------------------------------------*/
#define  DT_NON      0          /* no derived type */
#define  DT_PTR      1          /* pointer */
#define  DT_FCN      2          /* function */
#define  DT_ARY      3          /* array */

#define MKTYPE(basic, d1,d2,d3,d4,d5,d6) ((basic) | ((d1) <<  4) | ((d2) <<  6) | ((d3) <<  8) | ((d4) << 10) | ((d5) << 12) | ((d6) << 14))

/*------------------------------------------------------------------------*/
/* type packing constants and macros                                      */
/*------------------------------------------------------------------------*/
#define  N_BTMASK     017
#define  N_TMASK      060
#define  N_TMASK1     0300
#define  N_TMASK2     0360
#define  N_BTSHFT     4
#define  N_TSHIFT     2

#define  BTYPE(x)  ((x) & N_BTMASK)  
#define  ISINT(x)  (((x) >= T_CHAR && (x) <= T_GINT32) ||   \
		    ((x) >= T_UCHAR && (x) <= T_UGINT32) || (x) == T_ENUM)
#define  ISFLT(x)  ((x) == T_DOUBLE || (x) == T_FLOAT)
#define  ISPTR(x)  (((x) & N_TMASK) == (DT_PTR << N_BTSHFT)) 
#define  ISFCN(x)  (((x) & N_TMASK) == (DT_FCN << N_BTSHFT))
#define  ISARY(x)  (((x) & N_TMASK) == (DT_ARY << N_BTSHFT))
#define  ISSTR(x)  ((x) == T_STRUCT || (x) == T_UNION || (x) == T_ENUM)
#define  ISMOS(x)  ((x) == C_MOS    || (x) == C_MOU   || \
		    (x) == C_FIELD  || (x) == C_MOE)
#define  ISTAG(x)  ((x) == C_STRTAG || (x) == C_UNTAG || (x) == C_ENTAG)

#define  INCREF(x) ((((x)&~N_BTMASK)<<N_TSHIFT)|(DT_PTR<<N_BTSHFT)|(x&N_BTMASK))
#define  DECREF(x) ((((x)>>N_TSHIFT)&~N_BTMASK)|((x)&N_BTMASK))


/*------------------------------------------------------------------------*/
/*  AUXILIARY SYMBOL ENTRY                                                */
/*------------------------------------------------------------------------*/
#define SPACE(len, name)    char  name[len]

union auxent
{
        struct
	{
	    SPACE(4, _0_3);
            gint32    x_fsize;        /* size of struct in bits.     */
	    SPACE(4, _8_11);
            gint32    x_endndx;       /* ptr to next sym beyond .eos */
	    SPACE(2, _16_17);
	} x_tag;

        struct
	{
	    gint32    x_tagndx;       /* ptr to beginning of struct  */
	    gint32    x_fsize;        /* size of struct in bits.     */
	    SPACE(10, _8_17);
        } x_eos;

	struct 
	{
	    gint32    x_tagndx;       /* ptr to tag for function     */
	    gint32    x_fsize;        /* size of function in bits    */
	    gint32    x_lnnoptr;      /* file ptr to fcn line #      */
	    gint32    x_endndx;       /* ptr to next sym beyond .ef  */
	    SPACE(2, _16_17);
        } x_func;

        struct
	{
            gint32    x_regmask;      /* Mask of regs use by func    */
	    guint16   x_lnno; /* line number of block begin  */
	    guint16   x_lcnt; /* # line number entries in func */
	    gint32    x_framesize;    /* size of func local vars     */
	    gint32    x_endndx;       /* ptr to next sym beyond .eb  */
	    SPACE(2, _16_17);
	} x_block;

        struct
	{
	    gint32    x_tagndx;       /* ptr to tag for array type   */
	    gint32    x_fsize;        /* Size of array in bits.      */
            guint16   x_dimen[DIMNUM];
	} x_array;

	struct
	{
            gint32    x_tagndx;       /* str, un, or enum tag indx   */
	    gint32    x_fsize;        /* Size of symbol              */
	    SPACE(10, _10_17);
	} x_sym;

        struct
        {
	    char    x_fname[FILNMLEN];
        } x_file;

        struct
        {
            gint32   x_scnlen;  /* section length           */
            guint16  x_nreloc;  /* number of reloc entries  */
            guint16  x_nlinno;  /* number of line numbers   */
	    SPACE(8, _10_17);
        } x_scn;
};

#define SYMENT  struct syment
#define SYMESZ  18      /* sizeof(SYMENT) */

#define AUXENT  union auxent
#define AUXESZ  18      /* sizeof(AUXENT) */

/*------------------------------------------------------------------------*/
/*  NAMES OF "SPECIAL" SYMBOLS                                            */
/*------------------------------------------------------------------------*/
#define  _BF            ".bf"
#define  _EF            ".ef"
#define _STEXT          ".text"
#define _ETEXT          "etext"
#define _SDATA          ".data"
#define _EDATA          "edata"
#define _SBSS           ".bss"
#define _END            "end"
#define _CINITPTR       "cinit"

/*--------------------------------------------------------------------------*/
/*  ENTRY POINT SYMBOLS                                                     */
/*--------------------------------------------------------------------------*/
#define _START          "_start"
#define _MAIN           "_main"
