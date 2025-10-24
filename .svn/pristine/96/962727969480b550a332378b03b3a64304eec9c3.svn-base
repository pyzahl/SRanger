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
/* CLOAD.C  - Generic COFF Loader                      Version 2.91 5/90      */
/* Note:                                   updated for COFF2 by PZ 12/09/2002 */
/******************************************************************************/
/*                                                                            */
/*  This module contains functions to read in and load a COFF object file.    */
/*  The following routines are defined here:                                  */
/*                                                                            */
/*    cload()           - Main driver for COFF loader.                        */
/*    cload_headers()   - Read in the various headers of the COFF file.       */
/*    cload_data()      - Read in the raw data and load it into memory.       */
/*    cload_sect_data() - Read, relocate, and write out one section.          */
/*    cload_cinit()     - Process one buffer of C initialization records.     */
/*    cload_symbols()   - Read in the symbol table.                           */
/*    sym_read()        - Read and relocate a symbol and its aux entry.       */
/*    sym_name()        - Return a pointer to the name of a symbol.           */
/*    reloc_add()       - Add a symbol to the relocation symbol table.        */
/*    relocate()        - Perform a single relocation.                        */
/*    reloc_read()      - Read in and swap one relocation entry.              */
/*    reloc_size()      - Return the field size of a relocation type.         */
/*    reloc_sym()       - Search the relocation symbol table for a symbol.    */
/*    unpack()          - Extract a relocation field from object bytes.       */
/*    repack()          - Encode a relocated field into object bytes.         */
/*    cload_lineno()    - Read in & swap line number entries.                 */
/*    swap4byte()       - Swap the order of bytes in a gint32.                  */
/*    swap2byte()       - Swap the order of bytes in a short.                 */
/*                                                                            */
/*  The loader calls the following external functions to perform application  */
/*  specific tasks:                                                           */
/*                                                                            */
/*   set_reloc_amount() - Define relocation amounts for each section.         */
/*   mem_write()        - Load a buffer of data into memory.                  */
/*   loader()  	      - Download a programm to write to internal memory     */
/*   lookup_sym()       - Look up a symbol in an external symbol table.       */
/*   load_syms()        - Build the symbol table for the application.         */
/*   myalloc()          - Application version of malloc().                    */
/*   mralloc()          - Application version of realloc().                   */
/*   load_msg()         - Write diagnostic messages during loading.           */
/*                                                                            */
/******************************************************************************/
#include "header.h"


/*----------------------------------------------------------------------------*/
/* CONSTANTS, MACROS, VARIABLES, AND STRUCTURES FOR THE LOADER.               */
/*----------------------------------------------------------------------------*/
#ifndef MIN
# define MIN(a,b) ((a)<(b)?(a):(b))
# define MAX(a,b) ((a)>(b)?(a):(b))
#endif

#define MAXNSCNS 255                    /* MAXIMUM NUMBER OF SECTIONS         */

#ifdef TRUE
# undef TRUE
# undef FALSE
#endif

#define TRUE 1
#define FALSE 0

#define WORDSZ sizeof(T_DATA)           /* SIZE OF DATA UNITS IN OBJ FILE     */

/*----------------------------------------------------------------------------*/
/* APPLICATION VARIABLES                                                      */
/*----------------------------------------------------------------------------*/
FILE   *fin;                            /* INPUT FILE                         */
gint32     verbose      = FALSE;        /* PRINT PROGRESS INFO                */
extern gint32     f_proceed;            /* PROCEED ON ERROR                   */
gint32     need_data    = TRUE;            /* APPLICATION NEEDS RAW DATA         */
gint32     need_symbols = TRUE;            /* APPLICATION NEEDS SYMBOL TABLE     */
gint32     clear_bss    = FALSE;           /* CLEAR BSS SECTION                  */
gint32 	Address_c_int00 = 0;            /* Entry Point                        */
 

/*----------------------------------------------------------------------------*/
/* LOADER VARIABLES                                                           */
/*----------------------------------------------------------------------------*/
gint32     bss_sect;                       /* SECTION NUMBER OF BSS SECTION      */
gint32 	cinit_sect;                     /* SECTION NUMBER OF CINIT SECTION    */

FILHDR  file_hdr;                       /* FILE HEADER STRUCTURE              */
AOUTHDR o_filehdr;                      /* OPTIONAL (A.OUT) FILE HEADER       */
T_ADDR  entry_point;                    /* ENTRY POINT OF MODULE              */
T_ADDR  reloc_amount[MAXNSCNS];         /* AMOUNT OF RELOCATION PER SECTION   */
char   *sect_hdrs = NULL;               /* ARRAY OF SECTION HEADERS           */
char   *str_buf = NULL;                 /* STRING TABLE                       */
gint32     n_sections;                     /* NUMBER OF SECTIONS IN THE FILE     */
gint32     big_e_target;                   /* TARGET DATA IN BIG-ENDIAN FORMAT   */
gint32     curr_sect;                      /* SECTION NUMBER CURRENTLY LOADING   */
gint32     load_err;                       /* ERROR CODE RETURNED IF LOADER FAILS*/

static gint32     byte_swapped;            /* BYTE ORDERING OPPOSITE OF HOST     */
static T_SIZE  init_size = 0;           /* CURRENT SIZE OF C INITIALIZATION   */
static gint32     need_reloc;              /* RELOCATION REQUIRED                */

/*----------------------------------------------------------------------------*/
/* THIS STRUCTURE IS USED TO STORE THE RELOCATION AMOUNTS FOR SYMBOLS.        */
/* EACH RELOCATABLE SYMBOL HAS A CORRESPONDING ENTRY IN THIS TABLE.           */
/* THE TABLE IS SORTED BY SYMBOL INDEX; LOOKUP USES A BINARY SEARCH.          */
/*----------------------------------------------------------------------------*/
typedef struct
{
	gint16      rt_index;              /* INDEX OF SYMBOL IN SYMBOL TABLE    */
	gint16      rt_scnum;              /* SECTION NUMBER SYMBOL DEFINED IN   */
	guint32     rt_value;              /* RELOCATED VALUE OF SYMBOL          */
} RELOC_TAB;

/*----------------------------------------------------------------------------*/
/* THE RELOCATION SYMBOL TABLE IS ALLOCATED DYNAMICALLY, AND REALLOCATED      */
/* AS MORE SPACE IS NEEDED.                                                   */
/*----------------------------------------------------------------------------*/
#define RELOC_TAB_START 128             /* STARTING SIZE OF TABLE             */
#define RELOC_GROW_SIZE 128             /* REALLOC AMOUNT FOR TABLE           */

static RELOC_TAB *reloc_tab;            /* RELOCATION SYMBOL TABLE            */
static gint32        reloc_tab_size;       /* CURRENT ALLOCATED AMOUNT           */
static gint32        reloc_sym_index;      /* CURRENT SIZE OF TABLE              */


guint32 unpack();


/******************************************************************************/
/*                                                                            */
/* CLOAD() - Main driver for COFF loader.                                     */
/*                                                                            */
/******************************************************************************/
gint32 cload()
{
	gint32 result;

	loader();

	load_err = 0;
	result   = cload_headers() && cload_symbols() && cload_data();

	if (reloc_tab) free(reloc_tab);

	switch (load_err){
	case 0: break; // no error
	case E_FILE: printf("ERROR READING COFF FILE\n"); break;
	case E_FILE_H1: printf("ERROR READING COFF FILE HEADER1\n"); break;
	case E_FILE_H2: printf("ERROR READING COFF FILE HEADER2\n"); break;
	case E_FILE_H3: printf("ERROR READING COFF FILE HEADER3\n"); break;
	case E_FILE_H4: printf("ERROR READING COFF FILE HEADER4\n"); break;
	case E_FILE_D1: printf("ERROR READING COFF FILE DATA1\n"); break;
	case E_FILE_D2: printf("ERROR READING COFF FILE DATA2\n"); break;
	case E_FILE_D3: printf("ERROR READING COFF FILE DATA3\n"); break;
	case E_FILE_S1: printf("ERROR READING COFF FILE SYM1\n"); break;
	case E_FILE_S2: printf("ERROR READING COFF FILE SYM2\n"); break;
	case E_FILE_S3: printf("ERROR READING COFF FILE SYM3\n"); break;
	case E_FILE_R1: printf("ERROR READING COFF FILE RELOC1\n"); break;
	case E_MAGIC: printf("WRONG MAGIC NUMBER -- check target id/magic, current target is "PARAM_CONF_TARGET"\n"); break;
	case E_RELOC: printf("FILE IS NOT RELOCATABLE\n"); break;
	case E_SYM: printf("LOAD_SYM RETURNED FALSE\n"); break;
	case E_ALLOC: printf("MYALLOC OR MRALLOC RETURNED FALSE\n"); break;
	case E_SETRELOC: printf("SET_RELOC_AMOUNT RETURNED FALSE\n"); break;
	case E_MEMWRITE: printf("MEM_WRITE RETURNED FALSE\n"); break;
	default: break;
	}
	   
	return result;
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_HEADERS() - Read in the various headers of the COFF file.            */
/*                                                                            */
/******************************************************************************/
gint32 cload_headers()
{
	gint32 i;

	if (verbose) printf("\n/* Updated version of generic COFF loader, reads COFF2");
	if (verbose) printf("\n * Configured target is "PARAM_CONF_TARGET"\n */\n");

	byte_swapped = FALSE;
	need_reloc   = FALSE;
	bss_sect     = -1;
	cinit_sect   = -1;

	if (fseek(fin, 0L, 0) != 0 || !fread(&file_hdr, FILHSZ, 1, fin)) 
	{ load_err = E_FILE_H1; return FALSE; }

	/*-------------------------------------------------------------------------*/
	/* MAKE SURE THIS IS REALLY A COFF FILE. CHECK FOR SWAPPED FILES.          */
	/* DETERMINE BYTE ORDERING OF OBJECT DATA.                                 */
	/*-------------------------------------------------------------------------*/
	if (verbose) printf("\nMAGIC: %04x (as read)\n", file_hdr.f_magic);
	if (file_hdr.f_magic != MAGIC)
	{
		swap2byte(&file_hdr.f_magic);

		if (file_hdr.f_magic != MAGIC) { load_err = E_MAGIC; return FALSE; }

		byte_swapped = TRUE;
		swap2byte(&file_hdr.f_nscns);  swap4byte(&file_hdr.f_timdat);
		swap4byte(&file_hdr.f_symptr); swap4byte(&file_hdr.f_nsyms);
		swap2byte(&file_hdr.f_opthdr); swap2byte(&file_hdr.f_flags);
		swap2byte(&file_hdr.f_targetid);
	}
	if (verbose)
	{
		if (byte_swapped) 
			printf("LOCAL MASCHINE: byte swapping enabled, BIG ENDIAN\n");
		else
			printf("LOCAL MASCHINE: no byte swapping, LITTLE ENDIAN\n");
		printf("OPT FHDR SIZE: %04x \n", file_hdr.f_opthdr);
	}

	big_e_target = (file_hdr.f_flags & F_BIG);
	if (verbose) printf("TARGETID: %04x\n", file_hdr.f_targetid);

	/*-------------------------------------------------------------------------*/
	/* READ IN OPTIONAL HEADER, IF THERE IS ONE, AND SWAP IF NEEDED.           */
	/*-------------------------------------------------------------------------*/
	if (file_hdr.f_opthdr == AOUTSZ)
	{
		if (fseek(fin, OPTHDR_START, 0) != 0 || fread(&o_filehdr, file_hdr.f_opthdr, 1, fin) != 1) 
		{ load_err = E_FILE_H2; return FALSE; }

		if (verbose) printf("\nOPT FHDR MAGIC: %04x (as read)\n", o_filehdr.magic);
		if (byte_swapped)
		{
			swap2byte(&o_filehdr.magic);      swap2byte(&o_filehdr.vstamp);
			swap4byte(&o_filehdr.tsize);      swap4byte(&o_filehdr.dsize);
			swap4byte(&o_filehdr.bsize);      swap4byte(&o_filehdr.entrypt);
			swap4byte(&o_filehdr.text_start); swap4byte(&o_filehdr.data_start);
		}
		entry_point = o_filehdr.entrypt;
		if (verbose) printf("\nOPT FHDR ENTRYPT: %08x tsize: %08x\n", (int)o_filehdr.entrypt, (int)o_filehdr.tsize);
	}
	else if (file_hdr.f_opthdr && fseek(fin, (gint32)file_hdr.f_opthdr, 1) != 0)
	{ load_err = E_FILE_H3; return FALSE; }

	/*-------------------------------------------------------------------------*/
	/* READ IN SECTION HEADERS.                                                */
	/*-------------------------------------------------------------------------*/
	if (sect_hdrs) free(sect_hdrs);

	if (!(sect_hdrs = myalloc((n_sections = file_hdr.f_nscns) * SCNHSZ)))
	{ load_err = E_ALLOC;  return FALSE; }

	if (fread(sect_hdrs, SCNHSZ, n_sections, fin) != n_sections)
	{ load_err = E_FILE_H4;   return FALSE; }

	/*-------------------------------------------------------------------------*/
	/* SWAP SECTION HEADERS IF REQUIRED.  LOOK FOR BSS AND CINIT SECTIONS.     */
	/*-------------------------------------------------------------------------*/

	if (verbose) printf("\nSECTION[Num.]:  PHYSICAL_ADR VIRTUAL_ADR  SIZE\n");

	for (i = 0; i < n_sections; i++)
	{
		SCNHDR *sptr = SECT_HDR(i);

		if (byte_swapped)
		{
			swap4byte(&sptr->s_paddr);  swap4byte(&sptr->s_vaddr);
			swap4byte(&sptr->s_size);   swap4byte(&sptr->s_scnptr);
			swap4byte(&sptr->s_relptr); swap4byte(&sptr->s_lnnoptr);
			if (COFF_VERSION == 1){
				swap2byte(&sptr->s_nreloc); swap2byte(&sptr->s_nlnno);
				swap2byte(&sptr->s_flags);
			}else{
				swap4byte(&sptr->s_nreloc); swap4byte(&sptr->s_nlnno);
				swap4byte(&sptr->s_flags);
			}
		}

		if (verbose) printf("Section[%04d]:  0x%08x   0x%08x   0x%08x\n", 
				    i, (int)sptr->s_paddr, (int)sptr->s_vaddr, (int)sptr->s_size);

		reloc_amount[i] = 0;

		if ((sptr->s_flags & STYP_COPY) && !strcmp(sptr->s_name, CINIT))
			cinit_sect = i;

		if ((sptr->s_flags & STYP_BSS) && !strcmp(sptr->s_name, ".bss"))
			bss_sect = i;
	}

	/*-------------------------------------------------------------------------*/
	/* CALL AN EXTERNAL ROUTINE TO DETERMINE THE RELOCATION AMOUNTS FOR        */
	/* EACH SECTION.                                                           */
	/*-------------------------------------------------------------------------*/
	if (!set_reloc_amount()) { load_err = E_SETRELOC; return FALSE; }
	for (i = 0; i < n_sections; i++) need_reloc |= (reloc_amount[i] != 0);
	if (!need_data) need_reloc = FALSE;

	if (need_reloc && (file_hdr.f_flags & F_RELFLG)) 
	{ load_err = E_RELOC; return FALSE; }

	if (verbose) printf("\n");
	if (verbose) load_msg("   %d sections, %s format, %s data\n   %s\n",
			      n_sections, 
			      byte_swapped ? "swapped" : "unswapped",
			      big_e_target ? "big-E" : "little-E",
			      need_reloc   ? "Relocatable file" : "No reloc");
	if (verbose) printf("\n");

	return TRUE;
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_DATA() - Read in the raw data and load it into memory.               */
/*                                                                            */
/******************************************************************************/
gint32 cload_data()
{
	gint32 ok = TRUE;

	if (!need_data) return TRUE;

	/*-------------------------------------------------------------------------*/
	/* LOOP THROUGH THE SECTIONS AND LOAD THEM ONE AT A TIME.                  */
	/*-------------------------------------------------------------------------*/
	for (curr_sect = 0; curr_sect < n_sections && ok; curr_sect++)
	{
		SCNHDR *sptr = SECT_HDR(curr_sect);                        

		/*----------------------------------------------------------------------*/
		/* IF THIS IS THE TEXT SECTION, RELOCATE THE ENTRY POINT.               */
		/*----------------------------------------------------------------------*/
		if ((sptr->s_flags & STYP_TEXT) && !strcmp(sptr->s_name, ".text"))
			entry_point += reloc_amount[curr_sect];

		/*----------------------------------------------------------------------*/
		/* IGNORE EMPTY SECTIONS OR SECTIONS WHOSE FLAGS INDICATE THE           */
		/* SECTION IS NOT TO BE LOADED.  IF THE CLEAR_BSS FLAG IS SET, BSS      */
		/* IS "LOADED" EVEN THOUGH IT HAS NO DATA.  THE CINIT SECTION IS        */
		/* DEFERRED UNTIL LATER TO ENSURE BSS IS LOADED FIRST.                  */
		/*----------------------------------------------------------------------*/
		if ((sptr->s_scnptr || (curr_sect == bss_sect && clear_bss))    &&
		    (sptr->s_size)                                              &&
		    !(sptr->s_flags & STYP_DSECT)                               &&
		    (curr_sect != cinit_sect)                                   &&
		    !(sptr->s_flags & STYP_NOLOAD))
		{
			if (verbose) load_msg("   Section=%d  Loading <%s>, addr=0x%lx, size=0x%lx\n", 
					      curr_sect, sptr->s_name, sptr->s_vaddr, sptr->s_size);

			ok = cload_sect_data(sptr);

			if (verbose) load_msg(" *\n");
		}
	}

	/*-------------------------------------------------------------------------*/
	/* NOW LOAD THE CINIT SECTION.                                             */
	/*-------------------------------------------------------------------------*/
	if (cinit_sect != -1)
	{
		SCNHDR *sptr = SECT_HDR(curr_sect = cinit_sect);                        

		if (verbose) load_msg("   Autoinitialization from <%s>", sptr->s_name);

		ok = cload_sect_data(sptr);

		if (verbose) load_msg("\n");
	}
	return ok;
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_SECT_DATA() - Read, relocate, and write out the data for one section.*/
/*                                                                            */
/******************************************************************************/
gint32 cload_sect_data(sptr)
SCNHDR *sptr;
{
	T_ADDR        addr    = sptr->s_vaddr; /* CURRENT ADDRESS IN SECTION       */
	guint32       nbytes;                  /* BYTE COUNT WITHIN SECTION        */
	gint32        packet_size;             /* SIZE OF CURRENT DATA BUFFER      */
	gint32        excess  = 0;             /* BYTES LEFT FROM PREVIOUS BUFFER  */
	guint32       n_reloc = 0;             /* COUNTER FOR RELOCATION ENTRIES   */
	RELOC         reloc;                   /* RELOCATION ENTRY                 */
	guint8        packet[LOADBUFSIZE];     /* LOAD BUFFER                      */

	/*-------------------------------------------------------------------------*/
	/* READ THE FIRST RELOCATION ENTRY, IF THERE ARE ANY.                      */
	/* IF THIS IS A BSS SECTION, CLEAR THE LOAD BUFFER.                        */
	/*-------------------------------------------------------------------------*/
	if (need_reloc && sptr->s_nreloc &&
	    (fseek(fin, sptr->s_relptr, 0) != 0 || !reloc_read(&reloc)))
	{ load_err = E_FILE_D1; return FALSE; }

	if (curr_sect == bss_sect)
#ifdef OTIS
		if (mem_fill((TRG_MVAL)0, LOCTOBYTE(sptr->s_size), addr, sptr->s_page))
			return TRUE;
		else { load_err = E_MEMWRITE; return FALSE; }
#else
	for (nbytes = 0; nbytes < LOADBUFSIZE; ++nbytes) packet[nbytes] = 0;
#endif

	/*-------------------------------------------------------------------------*/
	/* COPY ALL THE DATA IN THE SECTION.                                       */
	/*-------------------------------------------------------------------------*/
	printf("CLOAD SECTION [of %04x items] at: %06x\n", sptr->s_size, addr);
	if (addr == 0){
		printf("Invalid destination, skipping.\n");
		if (f_proceed)
			return TRUE;
		else
			return FALSE;
	}

	for (nbytes = 0; nbytes < LOCTOBYTE(sptr->s_size); nbytes += packet_size)
	{
		gint32 j;

		/*----------------------------------------------------------------------*/
		/* READ IN A BUFFER OF DATA.  IF THE PREVIOUS RELOCATION SPANNED        */
		/* ACCROSS THE END OF THE LAST BUFFER, COPY THE LEFTOVER BYTES INTO     */
		/* THE BEGINNING OF THE NEW BUFFER.                                     */
		/*----------------------------------------------------------------------*/
		for (j = 0; j < excess; ++j) packet[j] = packet[packet_size + j];

		packet_size = MIN(LOCTOBYTE(sptr->s_size) - nbytes, LOADBUFSIZE);

		if(verbose) printf("\n    reading data at: 0x%08x, size: 0x%08x\n", (int)(sptr->s_scnptr + nbytes + excess), (int)(packet_size - excess));

		if ((curr_sect != bss_sect) &&
		    (fseek(fin, sptr->s_scnptr + nbytes + excess, 0) != 0 ||
		     fread(packet + excess, packet_size - excess, 1, fin) != 1))
		{ load_err = E_FILE_D2; return FALSE; }
		excess = 0;

		/*----------------------------------------------------------------------*/
		/* READ AND PROCESS ALL THE RELOCATION ENTRIES THAT AFFECT DATA         */
		/* CURRENTLY IN THE BUFFER.                                             */
		/*----------------------------------------------------------------------*/
		if (need_reloc)
			while (n_reloc < sptr->s_nreloc && 
			       reloc.r_vaddr < addr + BYTETOLOC(packet_size))
			{
				gint32 i = LOCTOBYTE(reloc.r_vaddr - addr);   /* BYTE INDEX OF FIELD */

				/*----------------------------------------------------------------*/
				/* IF THIS RELOCATION SPANS PAST THE END OF THE BUFFER,           */
				/* SET 'EXCESS' TO THE NUMBER OF REMAINING BYTES AND FLUSH THE    */
				/* BUFFER.  AT THE NEXT FILL, THESE BYTES WILL BE COPIED FROM     */
				/* THE END OF THE BUFFER TO THE BEGINNING AND THEN RELOCATED.     */
				/*----------------------------------------------------------------*/
				if (i + MAX(WORDSZ, reloc_size(reloc.r_type)) > packet_size)
				{ 
					i          -= i % LOADWORDSIZE;   /* DON'T BREAK WITHIN A WORD */
					excess      = packet_size - i; 
					packet_size = i;
					break;
				}

				/*----------------------------------------------------------------*/
				/* PERFORM THE RELOCATION AND READ IN THE NEXT RELOCATION ENTRY.  */
				/*----------------------------------------------------------------*/
				relocate(&reloc, packet + i, curr_sect);

				if (n_reloc++ < sptr->s_nreloc                                    &&
				    (fseek(fin, sptr->s_relptr + ((gint32)n_reloc * RELSZ), 0) != 0  ||
				     !reloc_read(&reloc)))
				{ load_err = E_FILE_D3; return FALSE; }
			}

		/*----------------------------------------------------------------------*/
		/* WRITE OUT THE RELOCATED DATA TO THE TARGET DEVICE.  IF THIS IS A     */
		/* CINIT SECTION, CALL A SPECIAL FUNCTION TO HANDLE IT.                 */
		/*----------------------------------------------------------------------*/
		if (!(curr_sect == cinit_sect ?
		      cload_cinit(sptr, packet, &packet_size, &excess) :
		      mem_write(packet, packet_size, addr + reloc_amount[curr_sect], sptr->s_page)))
		{ load_err = E_MEMWRITE; return FALSE; }

		/*----------------------------------------------------------------------*/
		/* KEEP TRACK OF THE ADDRESS WITHIN THE SECTION.                        */
		/*----------------------------------------------------------------------*/
		addr += BYTETOLOC(packet_size);

		if (verbose) load_msg(".");
	}
	return TRUE;
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_CINIT() - Process one buffer of C initialization records.            */
/*                                                                            */
/******************************************************************************/
gint32 cload_cinit(sptr, packet, packet_size, excess)
SCNHDR    *sptr;                         /* CURRENT SECTION                   */
guint8    *packet;                       /* LOAD BUFFER                       */
gint32    *packet_size;                  /* POINTER TO BUFFER SIZE            */
gint32    *excess;                       /* RETURNED NUMBER OF UNUSED BYTES   */
{
	gint32           i;                      /* BYTE COUNTER                      */
	gint32           init_packet_size;       /* SIZE OF CURRENT INITIALIZATION    */
	static T_ADDR init_addr;              /* ADDRESS OF CURRENT INITIALIZATION */

	/*-------------------------------------------------------------------------*/
	/*  PROCESS ALL THE INITIALIZATION RECORDS IN THE BUFFER.                  */
	/*-------------------------------------------------------------------------*/
	for (i = 0; i < *packet_size; i += init_packet_size)
	{
		/*----------------------------------------------------------------------*/
		/* IF STARTING A NEW INITIALIZATION, READ THE SIZE AND ADDRESS FROM     */
		/* THE TABLE.                                                           */
		/*----------------------------------------------------------------------*/
		if (init_size == 0)
		{
			T_SIZE temp;
			gint32    align;

			/*-------------------------------------------------------------------*/
			/* POSITION THE BYTE INDEX ON THE NEXT INIT RECORD.                  */
			/*-------------------------------------------------------------------*/
			if ((align = (i % INIT_ALIGN))) i += (INIT_ALIGN - align);

			/*-------------------------------------------------------------------*/
			/* IF THE SIZE AND ADDRESS ARE NOT FULLY CONTAINED IN THIS BUFFER,   */
			/* STOP HERE.  SET THE 'EXCESS' COUNTER TO THE NUMBER OF UNPROCESSED */
			/* BYTES - THESE WILL BE COPIED TO THE HEAD OF THE NEXT BUFFER.      */
			/*-------------------------------------------------------------------*/
			if (i + sizeof(T_SIZE) > *packet_size)
			{ *excess += *packet_size - i;  *packet_size = i;  break; }

			/*-------------------------------------------------------------------*/
			/* IF THE NEXT SIZE FIELD IS ZERO, BREAK.                            */
			/*-------------------------------------------------------------------*/
			temp = unpack(packet + i, sizeof(T_SIZE), sizeof(T_SIZE), 0);
			if (temp == 0) break;

			/*-------------------------------------------------------------------*/
			/* READ THE ADDRESS FIELD, IF IT'S ALL HERE.                         */
			/*-------------------------------------------------------------------*/
			if (i + sizeof(T_SIZE) + sizeof(T_ADDR) > *packet_size)
			{ *excess += *packet_size - i;  *packet_size = i;  break; }

			i         += sizeof(T_SIZE);
			init_size  = temp;
			init_addr  = unpack(packet + i, sizeof(T_ADDR), sizeof(T_ADDR), 0);
			i         += sizeof(T_ADDR);
		}

		/*----------------------------------------------------------------------*/
		/* WRITE OUT THE CURRENT PACKET, UP TO THE END OF THE BUFFER.           */
		/*----------------------------------------------------------------------*/
		if ((init_packet_size = MIN(*packet_size - i, init_size * INIT_WSIZE)))
		{
			if (!mem_write(packet + i, init_packet_size, init_addr, 
				       SECT_HDR(bss_sect)->s_page))
				return FALSE;

			init_addr += BYTETOLOC(init_packet_size);
			init_size -= init_packet_size / INIT_WSIZE;
		}
	}
	return TRUE;
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_SYMBOLS() - Read in the symbol table.                                */
/*                                                                            */
/******************************************************************************/
gint32 cload_symbols()
{
	gint32 str_size;
	int    first, next;
	SYMENT sym;
	AUXENT aux;

	if (!need_symbols && !need_reloc) return TRUE;

	/*------------------------------------------------------------------------*/
	/* ALLOCATE THE RELOCATION SYMBOL TABLE.                                  */
	/*------------------------------------------------------------------------*/
	if (need_reloc)
	{
		reloc_sym_index = 0;
		reloc_tab_size  = MIN(RELOC_TAB_START, file_hdr.f_nsyms);

		if (!(reloc_tab = myalloc(reloc_tab_size * sizeof(RELOC_TAB))))
		{ load_err = E_ALLOC; return FALSE; }
	}

	/*------------------------------------------------------------------------*/
	/* SEEK TO THE END OF THE SYMBOL TABLE AND READ IN THE SIZE OF THE STRING */
	/* TABLE. THEN, ALLOCATE AND READ THE STRING TABLE.                       */
	/*------------------------------------------------------------------------*/
	if (str_buf) free(str_buf);
	if (fseek(fin, file_hdr.f_symptr + (file_hdr.f_nsyms * SYMESZ), 0) != 0 ||
	    fread(&str_size, sizeof(gint32), 1, fin) != 1)
	{
		str_size = 0;
		str_buf  = NULL;
	}
	else 
	{
		if (byte_swapped) swap4byte(&str_size);

		if (!(str_buf = myalloc((gint32)str_size)))
		{ load_err = E_ALLOC; return FALSE; }

		*(gint32 *)str_buf = str_size;

		if (fread(str_buf + 4, (gint32)str_size - 4, 1, fin) != 1) 
		{ load_err = E_FILE_S1; return FALSE; }
	}

	if (verbose) load_msg("   %d symbols.  String table size=%d\n",
			      (int)file_hdr.f_nsyms, (int)(str_size ? str_size - 4 : 0L));

	/*------------------------------------------------------------------------*/
	/* IF THE APPLICATION NEEDS THE SYMBOL TABLE, LET IT READ IT IN.          */
	/* PASS NEED_RELOC TO THE APPLICATION SO THAT IT CAN CALL RELOC_ADD().    */
	/*------------------------------------------------------------------------*/

#if 0
	if (need_symbols) 
	{
		if (load_syms(need_reloc)) return TRUE;
		else { load_err = E_SYM; return FALSE; }
	}
#endif

	/*------------------------------------------------------------------------*/
	/*  READ THE SYMBOL TABLE AND BUILD THE RELOCATION SYMBOL TABLE           */
	/*  FOR SYMBOLS THAT CAN BE USED IN RELCOATION, STORE THEM IN A           */
	/*  SPECIAL SYMBOL TABLE THAT CAN BE SEARCHED QUICKLY DURING              */
	/*  RELOCATION.                                                           */
	/*------------------------------------------------------------------------*/
	for (first = 0; first < file_hdr.f_nsyms; first = next)
	{
		if (!(next = sym_read(first, &sym, &aux))) 
		{ load_err = E_FILE_S2; return FALSE; }
		   
		if (sym.n_sclass == C_EXT   || sym.n_sclass == C_EXTREF ||
		    sym.n_sclass == C_STAT  || sym.n_sclass == C_LABEL  ||
		    sym.n_sclass == C_BLOCK || sym.n_sclass == C_FCN) 
			if (!reloc_add(first, &sym)) return FALSE;
		   
		if(verbose > 1){
			int j;
//			printf("sym %16s:  0x%08x  scn:%d\n", sym._n._n_name, (int)sym.n_value, (int)sym.n_scnum);
			printf("sym ");
			for(j=0; j<16; j++){
				if(isprint(sym._n._n_name[j]))
					printf("%c", sym._n._n_name[j]);
				else
					printf(" ");
			}
			printf(":  0x%08x  scn:%d\n", (int)sym.n_value, (int)sym.n_scnum);
		}

		if (strncmp (sym._n._n_name, "_c_int00", 8) == 0)
			Address_c_int00 = sym.n_value;

// *****PZ: temp hack
// ** OK resolved now.		Address_c_int00 = 0x0de9;

	}
	return TRUE;
}


/******************************************************************************/
/*                                                                            */
/* SYM_READ() - Read and relocate a symbol and its aux entry.  Return the     */
/*              index of the next symbol.                                     */
/*                                                                            */
/******************************************************************************/
int sym_read(int index, SYMENT *sym, AUXENT *aux)
{
	/*------------------------------------------------------------------------*/
	/* READ IN A SYMBOL AND ITS AUX ENTRY.                                    */
	/*------------------------------------------------------------------------*/

	if (fseek(fin, file_hdr.f_symptr + (index * SYMESZ), 0) != 0 ||
	    fread(sym, SYMESZ, 1, fin) != 1                                ||
	    (sym->n_numaux && fread(aux, SYMESZ, 1, fin) != 1)) 
	{ load_err = E_FILE_S3; return FALSE; }

	if(0){
		printf("sym_read %04d  %16s\n", index, sym->_n._n_name);
		int i;
		for (i=0; i<SYMESZ; i+=2){
			char c1 = *(((char*)sym)+i);
			char c2 = *(((char*)sym)+i+1);
			guint16 i16 = *((guint16*)(((char*)sym)+i));
			guint32 i32 = *((guint32*)(((char*)sym)+i));
			if (c1<' ' || c1 > 'z') c1=' ';
			if (c2<' ' || c2 > 'z') c2=' ';
			printf("%c%c 0x%04x 0x%08x, ", c1,c2, (int)i16, (int)i32);
			if ((i+2)%8 == 0)
				printf("\n");
		}
		printf("\n");
	}

	if (byte_swapped)
	{
		/*--------------------------------------------------------------------*/
		/* SWAP THE SYMBOL TABLE ENTRY.                                       */
		/*--------------------------------------------------------------------*/
		if (sym->n_zeroes == 0) swap4byte(&sym->n_nptr);
		swap4byte(&sym->n_value);
		swap2byte(&sym->n_scnum);
		swap2byte(&sym->n_type);

		/*--------------------------------------------------------------------*/
		/* SWAP THE AUX ENTRY, BASED ON THE STORAGE CLASS.                    */
		/*--------------------------------------------------------------------*/
		if (sym->n_numaux) switch(sym->n_sclass)
		{
		case C_FILE    : break;

		case C_STRTAG  :
		case C_UNTAG   :
		case C_ENTAG   : swap4byte(&aux->x_tag.x_fsize);
			swap4byte(&aux->x_tag.x_endndx);
			break;

		case C_FCN     : if (!strcmp(sym->n_name, ".bf"))
			{
				swap2byte(&aux->x_block.x_lcnt);
				swap4byte(&aux->x_block.x_regmask); 
				swap4byte(&aux->x_block.x_framesize);
			}
			        
		case C_BLOCK   : swap2byte(&aux->x_block.x_lnno);
			swap4byte(&aux->x_block.x_endndx);
			break;

		case C_EOS     : swap4byte(&aux->x_eos.x_fsize);
			swap4byte(&aux->x_eos.x_tagndx);
			break;

		default        : /*-------------------------------------------------*/
			/* HANDLE FUNCTION DEFINITION SYMBOL               */
			/*-------------------------------------------------*/
			if (((sym->n_type >> 4) & 3) == DT_FCN)
			{
				swap4byte(&aux->x_func.x_tagndx);
				swap4byte(&aux->x_func.x_fsize);
				swap4byte(&aux->x_func.x_lnnoptr);
				swap4byte(&aux->x_func.x_endndx);
			}

			/*-------------------------------------------------*/
			/* HANDLE ARRAYS.                                  */
			/*-------------------------------------------------*/
			else if (((sym->n_type >> 4) & 3) == DT_ARY)
			{
				swap4byte(&aux->x_array.x_tagndx);
				swap4byte(&aux->x_array.x_fsize);
				swap2byte(&aux->x_array.x_dimen[0]);
				swap2byte(&aux->x_array.x_dimen[1]);
				swap2byte(&aux->x_array.x_dimen[2]);
				swap2byte(&aux->x_array.x_dimen[3]);
			}

			/*-------------------------------------------------*/
			/* HANDLE SECTION DEFINITIONS                      */
			/*-------------------------------------------------*/
			else if (sym->n_type == 0)
			{
				swap4byte(&aux->x_scn.x_scnlen);
				swap2byte(&aux->x_scn.x_nreloc);
				swap2byte(&aux->x_scn.x_nlinno);
			}

			/*-------------------------------------------------*/
			/* HANDLE MISC SYMBOL RECORD                       */
			/*-------------------------------------------------*/
			else
			{
				swap4byte(&aux->x_sym.x_fsize);
				swap4byte(&aux->x_sym.x_tagndx);
			}
		}
	}

	/*------------------------------------------------------------------------*/
	/* RELOCATE THE SYMBOL, BASED ON ITS STORAGE CLASS.                       */
	/*------------------------------------------------------------------------*/
	switch(sym->n_sclass)
	{
	case C_EXT     :
	case C_EXTREF  :
	case C_STAT    :
	case C_LABEL   :
	case C_BLOCK   :
	case C_FCN     : 
		/*------------------------------------------------------------------*/
		/* IF THE SYMBOL IS UNDEFINED, CALL AN APPLICATION ROUTINE TO LOOK  */
		/* IT UP IN AN EXTERNAL SYMBOL TABLE.  IF THE SYMBOL IS DEFINED,    */
		/* RELOCATE IT ACCORDING TO THE SECTION IT IS DEFINED IN.           */
		/*------------------------------------------------------------------*/
		if (sym->n_scnum == 0) 
			lookup_sym(index, sym, aux);
		else if (sym->n_scnum > 0) 
			sym->n_value += reloc_amount[sym->n_scnum - 1];
	  
	}
	return (index + sym->n_numaux + 1);
}


/******************************************************************************/
/*                                                                            */
/* SYM_NAME() - Return a pointer to the name of a symbol in either the symbol */
/*              entry or the string table.                                    */
/*                                                                            */
/******************************************************************************/
char *sym_name(symptr)
SYMENT *symptr;
{
	static char temp[9];

	if (symptr->n_zeroes == 0) return(str_buf + symptr->n_offset);

	strncpy (temp, symptr->n_name, 8);
	temp[8] = 0;
	return temp;
}


/******************************************************************************/
/*                                                                            */
/* RELOC_ADD() - Add an entry to the relocation symbol table.  This table     */
/*               stores relocation information for each relocatable symbol.   */
/*                                                                            */
/******************************************************************************/
gint32 reloc_add(index, sym)
guint32 index;
SYMENT      *sym;
{
	if (!need_reloc) return TRUE;

	if (reloc_sym_index >= reloc_tab_size)
	{
		reloc_tab_size += RELOC_GROW_SIZE;
		reloc_tab       = mralloc(reloc_tab, reloc_tab_size * sizeof(RELOC_TAB));

		if (!reloc_tab) { load_err = E_ALLOC; return FALSE; }
	}
	reloc_tab[reloc_sym_index  ].rt_index = index;
	reloc_tab[reloc_sym_index  ].rt_scnum = sym->n_scnum;
	reloc_tab[reloc_sym_index++].rt_value = sym->n_value;

	return TRUE;
}


/******************************************************************************/
/*                                                                            */
/* RELOCATE() - Perform a single relocation by patching the raw data.         */
/*                                                                            */
/******************************************************************************/
gint32 relocate(rp, data, s)
RELOC         *rp;                   /* RELOCATION ENTRY                   */
unsigned char *data;                 /* DATA BUFFER                        */
gint32            s;                    /* INDEX OF CURRENT SECTION           */
{
	gint32 fieldsz = reloc_size(rp->r_type);     /* SIZE OF ACTUAL PATCH VALUE    */
	gint32 wordsz  = MAX(fieldsz, WORDSZ);       /* SIZE OF CONTAINING FIELD      */
	gint32 objval;                              /* FIELD TO BE PATCHED           */
	gint32 reloc_amt;                           /* AMOUNT OF RELOCATION          */

	if (rp->r_type == R_ABS) return 0;          /* NOTHING TO DO                 */

	/*-------------------------------------------------------------------------*/
	/* LOOK UP THE SYMBOL BEING REFERENCED IN THE RELOCATION SYMBOL TABLE.     */
	/* USE THE SYMBOL VALUE TO CALCULATE THE RELOCATION AMOUNT:                */
	/* 1) IF THE SYM INDEX IS -1 (INTERNAL RELOCATION) USE THE RELOCATION      */
	/*    AMOUNT OF THE CURRENT SECTION.                                       */
	/* 2) IF THE SYMBOL WAS UNDEFINED (DEFINED IN SECTION 0), USE THE          */
	/*    SYMBOL'S VALUE.                                                      */
	/* 3) IF THE SYMBOL HAS A POSITIVE SECTION NUMBER, USE THE RELOCATION      */
	/*    AMOUNT FOR THE SECTION IN WHICH THE SYMBOL IS DEFINED.               */
	/* 4) OTHERWISE, THE SYMBOL IS ABSOLUTE, SO THE RELOCATION AMOUNT IS 0.    */
	/*-------------------------------------------------------------------------*/
	if (rp->r_symndx == -1) reloc_amt = reloc_amount[s];                         
	else 
	{
		gint32 rt_index = reloc_sym(rp->r_symndx);       /* INDEX IN RELOC TABLE   */
		gint32 sect_ref = reloc_tab[rt_index].rt_scnum;  /* SECTION WHERE DEFINED  */
		reloc_amt    = sect_ref == 0 ? reloc_tab[rt_index].rt_value 
			: sect_ref >  0 ? reloc_amount[sect_ref - 1]
			: 0;
	}

	/*-------------------------------------------------------------------------*/
	/* EXTRACT THE RELOCATABLE FIELD FROM THE OBJECT DATA.                     */
	/*-------------------------------------------------------------------------*/
	objval = unpack(data, fieldsz, wordsz, BIT_OFFSET(rp->r_vaddr));

	/*-------------------------------------------------------------------------*/
	/* MODIFY THE FIELD BASED ON THE RELOCATION TYPE.                          */
	/*-------------------------------------------------------------------------*/
	switch (rp->r_type)
	{
		/*----------------------------------------------------------------------*/
		/* NORMAL RELOCATIONS: ADD IN THE RELOCATION AMOUNT.                    */
		/*----------------------------------------------------------------------*/
	case R_RELBYTE:
	case R_RELWORD:
	case R_REL24:
	case R_RELLONG:
	case R_PARTLS16:
		objval += reloc_amt;
		break;

		/*----------------------------------------------------------------------*/
		/* 34010 ONE'S COMPLEMENT RELOCATION.  SUBTRACT INSTEAD OF ADD.         */
		/*----------------------------------------------------------------------*/
	case R_OCRLONG:
		objval -= reloc_amt;
		break;

		/*----------------------------------------------------------------------*/
		/* 34020 WORD-SWAPPED RELOCATION.  SWAP BEFORE RELOCATING.              */
		/*----------------------------------------------------------------------*/
	case R_GSPOPR32:
		objval  = ((objval >> 16) & 0xFFFF) | (objval << 16); 
		objval += reloc_amt;
		objval  = ((objval >> 16) & 0xFFFF) | (objval << 16);
		break; 

		/*----------------------------------------------------------------------*/
		/* PC-RELATIVE RELOCATIONS.  IN THIS CASE THE RELOCATION AMOUNT         */
		/* IS ADJUSTED BY THE PC DIFFERENCE.   IF THIS IS AN INTERNAL           */
		/* RELOCATION TO THE CURRENT SECTION, NO ADJUSTMENT IS NEEDED.          */
		/*----------------------------------------------------------------------*/
	case R_PCRBYTE:
	case R_PCRWORD:
	case R_GSPPCR16:
	case R_GSPPCA16:
	case R_PCRLONG:
	case R_PCR24:
	{
		gint32           shift = 8 * (4 - fieldsz);
		guint32 pcdif = reloc_amount[s];

		/*----------------------------------------------------------------*/
		/* HANDLE SPECIAL CASES OF JUMPING FROM ABSOLUTE SECTIONS (SPECIAL*/
		/* RELOC TYPE) OR TO ABSOLUTE DESTINATION (SYMNDX == -1).  IN     */
		/* EITHER CASE, SET THE APPROPRIATE RELOCATION AMOUNT TO 0.       */
		/*----------------------------------------------------------------*/
		if( rp->r_symndx == -1 )      reloc_amt = 0;
		if( rp->r_type == R_GSPPCA16) pcdif = 0;

		reloc_amt -= pcdif;

		if (rp->r_type == R_GSPPCR16 || rp->r_type == R_GSPPCA16)
			reloc_amt >>= 4;                              /* BITS TO WORDS */

		objval  = (gint32)(objval << shift) >> shift;      /* SIGN EXTEND   */
		objval += reloc_amt;
		break;
	}

	/*----------------------------------------------------------------------*/
	/* 320C30 PAGE-ADDRESSING RELOCATION.  CALCULATE THE ADDRESS FROM       */
	/* THE 8-BIT PAGE VALUE IN THE FIELD, THE 16-BIT OFFSET IN THE RELOC    */
	/* ENTRY, AND THE RELOCATION AMOUNT.  THEN, STORE THE 8-BIT PAGE        */
	/* VALUE OF THE RESULT BACK IN THE FIELD.                               */
	/*----------------------------------------------------------------------*/
	case R_PARTMS8:
		objval = ((objval << 16) + rp->r_disp + reloc_amt) >> 16;
		break;

		/*----------------------------------------------------------------------*/
		/* DSP(320) PAGE-ADDRESSING.  CALCULATE ADDRESS FROM THE 16-BIT         */
		/* VALUE IN THE RELOCATION FIELD PLUS THE RELOCATION AMOUNT.  OR THE    */
		/* TOP 9 BITS OF THIS RESULT INTO THE RELOCATION FIELD.                 */
		/*----------------------------------------------------------------------*/
	case R_PARTMS9:
		objval = (objval & 0xFE00) | 
			(((rp->r_disp + reloc_amt) >> 7) & 0x1FF);
		break;

		/*----------------------------------------------------------------------*/
		/* DSP(320) PAGE-ADDRESSING.  CALCULATE ADDRESS AS ABOVE, AND OR THE    */
		/* 7-BIT DISPLACEMENT INTO THE FIELD.                                   */
		/*----------------------------------------------------------------------*/
	case R_PARTLS7:
		objval = (objval & 0x80) | ((rp->r_disp + reloc_amt) & 0x7F);
		break;

		/*----------------------------------------------------------------------*/
		/* DSP(320) 13-BIT CONSTANT.  RELOCATE ONLY THE LOWER 13 BITS OF THE    */
		/* FIELD.                                                               */
		/*----------------------------------------------------------------------*/
	case R_REL13:
		objval = (objval & 0xE000) | ((objval + reloc_amt) & 0x1FFF);
		break;

		/*--------------------------------------------------------------------*/
		/* RR(370) MSB RELOCATION.  CALCULATE ADDRESS FROM THE 16-BIT VALUE   */
		/* IN THE RELOCATION ENTRY PLUS THE RELOCATION AMOUNT.  PATCH THE     */
		/* MSB OF THE RESULT INTO THE RELOCATION FIELD.                       */
		/*--------------------------------------------------------------------*/
	case R_HIWORD:
		objval += (rp->r_disp += reloc_amt) >> 8;
		break;
	}

	/*-------------------------------------------------------------------------*/
	/* PACK THE RELOCATED FIELD BACK INTO THE OBJECT DATA.                     */
	/*-------------------------------------------------------------------------*/
	repack(objval, data, fieldsz, wordsz, 0);
	return 0;
} 


/******************************************************************************/
/*                                                                            */
/* RELOC_READ() - Read a single relocation entry.                             */
/*                                                                            */
/******************************************************************************/
gint32 reloc_read(rptr)
RELOC *rptr;
{

	if (fread(rptr, RELSZ, 1, fin) != 1)
	{ load_err = E_FILE_R1; return FALSE; }

	if (byte_swapped)
	{
		swap4byte(rptr->r_vaddr);  swap2byte(rptr->r_symndx);
		swap2byte(rptr->r_disp);   swap2byte(rptr->r_type);  
	}
	return TRUE;
}



/******************************************************************************/
/*                                                                            */
/* RELOC_SIZE() - Return the field size in bytes of a relocation type.        */
/*                                                                            */
/******************************************************************************/
gint32 reloc_size(gint32 type)
{
	switch (type)
	{
	case R_HIWORD:
	case R_SUBSCRIPT:
	case R_RELBYTE:
	case R_PCRBYTE:
	case R_PARTMS8:
	case R_PARTLS7:      return 1;

	case R_RELWORD:
	case R_PCRWORD:
	case R_GSPPCR16:
	case R_GSPPCA16:
	case R_PARTLS16:   
	case R_PARTMS9:
	case R_REL13:        return 2;

	case R_REL24:
	case R_PCR24:        return 3;             

	case R_GSPOPR32:
	case R_RELLONG:
	case R_PCRLONG:
	case R_OCRLONG:      return 4;           

	default:             return 0;
	}
}


/******************************************************************************/
/*                                                                            */
/* RELOC_SYM() - Search the relocation symbol table for a symbol with the     */
/*               specified index.                                             */
/*                                                                            */
/******************************************************************************/
gint32 reloc_sym(index)
gint32 index;
{
	gint32 i = 0,
		j = reloc_sym_index - 1;

	/*-------------------------------------------------------------------------*/
	/* THIS IS A SIMPLE BINARY SEARCH (THE RELOC TABLE IS ALWAYS SORTED).      */
	/*-------------------------------------------------------------------------*/
	while (i <= j)
	{
		gint32 m = (i + j) / 2;
		if      (reloc_tab[m].rt_index < index) i = m + 1;
		else if (reloc_tab[m].rt_index > index) j = m - 1;
		else return m; 
	}
	return 0;
}


/******************************************************************************/
/*                                                                            */
/*  UNPACK() - Extract a relocation field from object bytes and convert into  */
/*             a gint32 so it can be relocated.                                 */
/*                                                                            */
/******************************************************************************/
guint32 unpack(data, fieldsz, wordsz, bit_addr)
unsigned char *data;
gint32 fieldsz;
gint32 wordsz;
gint32 bit_addr;                              /* BIT ADDRESS WITHIN BYTE      */
{
	register gint32 i;
	gint32 r = bit_addr;                          /* RIGHT SHIFT VALUE            */
	gint32 l = 8 - r;                             /* LEFT SHIFT VALUE             */
	guint32 objval = 0;

	if (!big_e_target)
	{
		/*---------------------------------------------------------------------*/
		/* TAKE THE FIRST 'fieldsz' BYTES AND CONVERT                          */
		/*---------------------------------------------------------------------*/
		if (r == 0)
			for (i = fieldsz - 1; i >= 0; --i) 
				objval = (objval << 8) | data[i];
		else
		{
			for (i = fieldsz; i > 0; --i)
				objval = (objval << 8) | (data[i] << l) | (data[i-1] >> r);
    
			data[0]       = (data[0]       << l) >> l;
			data[fieldsz] = (data[fieldsz] >> r) << r;
		}
	}
	else      /* MSBFIRST */
	{
		/*---------------------------------------------------------------------*/
		/* TAKE THE LAST 'fieldsz' BYTES.                                      */
		/*---------------------------------------------------------------------*/
		if (r == 0)
			for (i = wordsz - fieldsz; i < wordsz; ++i) 
				objval = (objval << 8) | data[i];
		else
		{
			gint32 firstbyte = wordsz - fieldsz;

			for (i = firstbyte; i < wordsz; ++i)
				objval = (objval << 8) | (data[i] << r) | (data[i+1] >> l);

			data[firstbyte] = (data[firstbyte] >> l) << l;
			data[wordsz]    = (data[wordsz]    << r) >> r;
		}
	}
	return objval;
}


/******************************************************************************/
/*                                                                            */
/* REPACK() - Encode a binary relocated field back into the object data.      */
/*                                                                            */
/******************************************************************************/
void repack(objval, data, fieldsz, wordsz, bit_addr)
guint32 objval;
unsigned char *data;
gint32 fieldsz;
gint32 wordsz;
gint32 bit_addr;  
{
	register gint32 i;
	gint32 r = bit_addr;                          /* RIGHT SHIFT VALUE            */
	gint32 l = 8 - r;                             /* LEFT SHIFT VALUE             */

	if (!big_e_target)
	{
		/*---------------------------------------------------------------------*/
		/* ENCODE LSB OF VALUE FIRST                                           */
		/*---------------------------------------------------------------------*/
		if (r == 0)
			for (i = 0; i < fieldsz; objval >>= 8) data[i++] = objval;
		else
		{
			data[0] |= (objval << r);
			objval  >>= l;
			for (i = 1; i < fieldsz; objval >>= 8)  data[i++] = objval;
			data[fieldsz] |= objval;
		}
	}
	else   /* MSBFIRST */
	{
		/*---------------------------------------------------------------------*/
		/* ENCODE MSB OF VALUE FIRST                                           */
		/*---------------------------------------------------------------------*/
		if (r == 0)                       
			for (i = wordsz - 1; i >= wordsz - fieldsz; objval >>= 8)
				data[i--] = objval;               
		else 
		{
			gint32 firstbyte = wordsz - fieldsz;

			data[wordsz] |= (objval << l); 
			objval >>= r;
			for (i = wordsz - 1; i > firstbyte; objval >>= 8) data[i--] = objval;
			data[firstbyte] |= objval; 
		}
	}
}


/******************************************************************************/
/*                                                                            */
/* CLOAD_LINENO() - Read in, swap, and relocate line number entries.  This    */
/*                  function is not called directly by the loader, but by the */
/*                  application when it needs to read in line number entries. */
/*                                                                            */
/******************************************************************************/
gint32 cload_lineno(filptr, count, lptr, scnum) 
gint32    filptr;                     /* WHERE TO READ FROM                  */
gint32     count;                      /* HOW MANY TO READ                    */
LINENO *lptr;                       /* WHERE TO PUT THEM                   */
gint32     scnum;                      /* SECTION NUMBER OF THESE ENTRIES     */
{
	gint32 i;

	/*------------------------------------------------------------------------*/
	/* READ IN THE REQUESTED NUMBER OF LINE NUMBER ENTRIES AS A BLOCK.        */
	/*------------------------------------------------------------------------*/
	if (fseek(fin, filptr, 0) != 0 ||
	    fread(lptr, count, LINESZ, fin) != LINESZ) 
	{ load_err = E_FILE; return FALSE; }

	/*------------------------------------------------------------------------*/
	/* SWAP AND RELOCATE EACH ENTRY, AS NECESSARY.                            */
	/*------------------------------------------------------------------------*/
	if (byte_swapped || reloc_amount[scnum - 1])
		for (i = 0; i < count; i++)
		{
			if (byte_swapped)
			{
				swap2byte(&lptr->l_lnno);
				swap4byte(&lptr->l_addr.l_paddr);
			}

			if (lptr->l_lnno != 0) 
				lptr->l_addr.l_paddr += reloc_amount[scnum - 1];

			lptr = (LINENO *) (((char *)lptr) + LINESZ);
		}
    
	return TRUE;
}

/******************************************************************************/
/*                                                                            */
/*  SWAP4BYTE() - Swap the order of bytes in a gint32.                          */
/*                                                                            */
/******************************************************************************/
void swap4byte(addr)
gint32 *addr;
{
	gint32 temp1, temp2, temp3, temp4;

	temp1 = (*addr)       & 0xFF;
	temp2 = (*addr >> 8)  & 0xFF;
	temp3 = (*addr >> 16) & 0xFF;
	temp4 = (*addr >> 24) & 0xFF;

	*addr = (temp1 << 24) | (temp2 << 16) | (temp3 << 8) | temp4;
}


/******************************************************************************/
/*                                                                            */
/*  SWAP2BYTE() - Swap the order of bytes in a short.                         */
/*                                                                            */
/******************************************************************************/
void swap2byte(addr)
short *addr;
{
	unsigned short temp1,temp2;

	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

