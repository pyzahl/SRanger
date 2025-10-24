/*
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home: http://sranger.sf.net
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

#include <ctype.h>
#include <time.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <curses.h>
#include <sys/ioctl.h>
#include <glib.h>
#include <time.h>

#include "header.h"
#include "bcemu.h"

#include "sranger_ioctl.h"
#include "sranger_memlayout.h"

#define DEFAULT_DEVICE "/dev/sranger0"
#define START_MESSAGE "COFF2 Loader/Terminal Emulator for Signal Ranger SP2/USB\n"\
                      "Version 0.10, Copyright (C) 2002,2003 Percy Zahl\n"\
                      "Loadusb comes with ABSOLUTELY NO WARRANTY; for details type `loadusb -W'.\n"\
                      "This is free software, and you are welcome to redistribute it\n"\
                      "under certain conditions; type `loadusb -W' for details.\n"

gint32 load_coff ();
void terminal ();
gint32 control (gint32 code);

gint32 dsp=0;

gint32 previous_sec;
char devicepath[256];

#if MSDOS
#define READ_BIN "rb"
#else
#define READ_BIN "r"
#endif

#define BYTE unsigned char

/*--------------------------------------------------------------------------*/
/* LOADER DEFINITIONS                                                       */
/*--------------------------------------------------------------------------*/

guint32 reloc  = 0;                 /* RELOCATION AMOUNT              */
gint32           quiet  = 0;                 /* NO BANNER                      */
gint32           uldump = 0;                 /* generate ULONG Dump            */
gint32           simulate = 0;               /* no loading or rest, simulate only */
gint32           kernel_load = 0;            /* SRkernel load mode             */
gint32           kernel_length = 0;          /* used to return SRkernel length */
gint32           terminalflg = 0;            /* Start Terminalemulator         */

extern gint32 	Address_c_int00;            /* Entry Pogint32                        */




/* Dump Utility */
void dumpbuffer(unsigned char *buffer, gint32 size, gint32 i0){
  gint32 i,j,in;
  in=size;
  for(i=i0; i<in; i+=16){
    printf("%04X:",i>>1);
    for(j=0; (j<16) && (i+j)<size; j++)
      printf(" %02x",buffer[i+j]);
    printf("   ");
    for(j=0; (j<16) && (i+j)<size; j++)
      if(isprint(buffer[j+i]))
	printf("%c",buffer[i+j]);
      else
	printf(".");
    printf("\n");
  }
}

void dumpbuffer_a0(unsigned char *buffer, gint32 size, gint32 i0, gint32 a0){
  gint32 i,j,in;
  in=size;
  for(i=i0; i<in; i+=16){
    printf("%04X:",(i>>1)+a0);
    for(j=0; (j<16) && (i+j)<size; j++)
      printf(" %02x",buffer[i+j]);
    printf("   ");
    for(j=0; (j<16) && (i+j)<size; j++)
      if(isprint(buffer[j+i]))
	printf("%c",buffer[i+j]);
      else
	printf(".");
    printf("\n");
  }
}

void fdumpbuffer_a0(char *fname, unsigned char *buffer, gint32 size, gint32 i0, gint32 a0){
  gint32 i,j,in;
  FILE *fd;
  in=size;
  fd = fopen (fname, "w");
  for(i=i0; i<in; i+=16){
    fprintf(fd, "%04X:",(i>>1)+a0);
    for(j=0; (j<16) && (i+j)<size; j++)
      fprintf(fd, " %02x", buffer[i+j]);
    fprintf(fd, "   ");
    for(j=0; (j<16) && (i+j)<size; j++)
      if(isprint(buffer[j+i]))
	fprintf(fd, "%c", buffer[i+j]);
      else
	fprintf(fd, ".");
    fprintf(fd, "\n");
  }
  fclose (fd);
}

void swapgu16(guint16 *addr)
{
	guint16 temp1,temp2;

	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

void swapshort(gint16 *addr)
{
	guint16 temp1,temp2;

	temp1 = temp2 = *((guint16*)addr);
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

void swaplong (gint32 *addr){
    guint32 temp1, temp2, temp3, temp4;

    temp1 = (*((guint32*)addr))       & 0xFF;
    temp2 = ((*((guint32*)addr)) >> 8)  & 0xFF;
    temp3 = ((*((guint32*)addr)) >> 16) & 0xFF;
    temp4 = ((*((guint32*)addr)) >> 24) & 0xFF;

    *addr = (temp1 << 24) | (temp2 << 16) | (temp3 << 8) | temp4;
}

void write_iy(char *fname, unsigned char *buffer, gint32 size){
	gint32 i;
	FILE *fd;
	fd = fopen (fname, "w");
	for(i=0; i<size; i+=2){
		gint16 y,sy;
		y = sy = *(gint16*)(&buffer[i]);
		swapshort (&sy);
		fprintf(fd, "%d %d %d\n", i>>1, y, sy);
	}
	fclose (fd);
} 

void write_iyl(char *fname, unsigned char *buffer, gint32 size){
	gint32 i;
	FILE *fd;
	fd = fopen (fname, "w");
	for(i=0; i<size; i+=4){
		gint32 y,sy;
		y = sy = *(gint32*)(&buffer[i]);
		swaplong (&sy);
		fprintf(fd, "%d %d %d\n", (int)(i>>2), (int)y, (int)sy);
	}
	fclose (fd);
} 

/* Dump Diff Utility */
void diffbuffer(unsigned char *buffer1, unsigned char *buffer2, gint32 size, gint32 i0, gint32 diff){
  gint32 i,j,in,dflg=1;
  in=size;
  for(i=i0; i<in; i+=16){

    if(diff)
      for(dflg=0, j=0; (j<16) && (i+j)<size; j++)
	if(buffer1[i+j] != buffer2[i+j]){
	  dflg=1;
	  break;
	}

    if(dflg){
      printf("A-%04X:",i);
      for(j=0; (j<16) && (i+j)<size; j++)
	printf(" %02x",buffer1[i+j]);
      printf("   ");
      for(j=0; (j<16) && (i+j)<size; j++)
	if(isprint(buffer1[j+i]))
	  printf("%c",buffer1[i+j]);
	else
	  printf(".");
      printf("\n");
      
      printf("B-%04X:",i);
      for(j=0; (j<16) && (i+j)<size; j++)
	printf(" %02x",buffer2[i+j]);
      printf("   ");
      for(j=0; (j<16) && (i+j)<size; j++)
	if(isprint(buffer2[j+i]))
	  printf("%c",buffer2[i+j]);
	else
	  printf(".");
      printf("\n");
    }
  }
}

/* Diff Utility */
gint32 diffbuf(unsigned char *buffer1, unsigned char *buffer2, gint32 size, gint32 i0){
  gint32 i;
  for(i=i0; i<size; i++)
    if(buffer1[i] != buffer2[i])
      return(i+1);
  return 0;
}

gint32 OpenDevice(){
	if((dsp = open(devicepath, O_RDWR)) == 0){
		printf("Can´t open %s - no permissions ?\n", devicepath);
		return -1;
	}
	else{
		int ret;
		guint32 vendor, product;
		if(dsp <= 0){
			printf("Error: open device <%s> failed, reason: %s\n"
			       "please check:\n"
			       "-> that the device exists and has proper access rights\n"
			       "-> that the kernel module loaded\n"
			       "-> the USB connection to SignalRanger\n"
			       "-> that the SR-SP2 is powered on\n"
			       "-> use option -d /dev/... to specify path to other device\n\n",
			       devicepath, 
			       strerror(errno));
			return -1;
		}
		if ((ret=ioctl(dsp, SRANGER_IOCTL_VENDOR, (int)&vendor)) < 0){
			printf("Error %s, cannot query VENDOR\n"
			       "Device: %s\n"
			       "Problems may be: -wrong device (use -d /dev/...)\n"
			       "                 -wrong or no driver loaded\n\n", 
			       strerror(ret), devicepath);
			close(dsp);
			dsp = 0;
			return -1;
		}
		printf("Product: 0x%04x\n", vendor);
		if ((ret=ioctl(dsp, SRANGER_IOCTL_PRODUCT, (int)&product)) < 0){
			printf("Error %s, cannot query PRODUCT\n"
			       "Device: %s\n"
			       "Problems may be: -wrong device (use -d /dev/...)\n"
			       "                 -wrong or no driver loaded\n\n", 
			       strerror(ret), devicepath);
			close(dsp);
			dsp = 0;
			return -1;
		}
		printf("Product: 0x%04x\n", product);
		if (vendor == 0x0a59){
			switch (product){
			case 0x0101:
				printf("--> B.Paillard, Signal Ranger -- not yet supported!\n");
				break;
			case 0x0103:
				printf("--> B.Paillard, Signal Ranger SP2 -- OK.\n");
				break;
			default:
				printf("--> B.Paillard, unkown product\n");
				break;
			}
		}else{
			printf("unkown vendor, exiting\n");
			close(dsp);
			dsp = 0;
			return -1;
		}
	}
	return 0;
}

gint32 run_mem_test (gint32 address, gint32 length, gint32 space){
		guint32 testpat[] = { 0xffff, 0xff00, 0x00ff, 0x0ff0, 0xf00f,
									 0x1234, 0x6789, 0xabcd, 0x01ef, 0x3456,
									 0x1133, 0x3311, 0x55ee, 0xee55, 0x6677,
									 0x0ee0, 0x7711, 0x0815, 0x1313, 0x1111,
									 0x0001, 0x0010, 0x0100, 0x1000,
									 0x0002, 0x0020, 0x0200, 0x2000,
									 0x0004, 0x0040, 0x0400, 0x4000,
									 0x0008, 0x0080, 0x0800, 0x8000,
									 0xfffe, 0xffef, 0xfeff, 0xefff,
									 0x0000 };
		gint32 i,n,ret=0,nerr=0,erradr=0;
		guint16 *buffer, *orig;

		GTimer *gtimer=NULL;
		guint32 words_moved=0;

		switch (space){
		case SRANGER_SEEK_PROG_SPACE: break;
		case SRANGER_SEEK_DATA_SPACE: break;
		default: return -1;
		}

		orig = g_new (guint16, length * sizeof(guint16));
		buffer = g_new (guint16, length * sizeof(guint16));

		gtimer = g_timer_new();
		g_timer_start (gtimer);

		printf ("** Memtest ** Storing original data\n");
		printf ("lseek %04x: %x\n", address, ret=lseek (dsp, address, space));
		printf ("read: %x\n", ret=read (dsp, orig, length<<1));
		words_moved += length;

		printf ("** Memtest ** [%04x::%04x]\n", address, length);
		for (i=0; ; ++i){
				for (n=0; n<length; ++n)
						buffer[n] = testpat[i];
				printf ("Memtest[%d] with pattern %04x ...\n", i, buffer[0]);
				printf ("lseek %04x: %x", address, ret=lseek (dsp, address, space));
				printf (" -- %s\n", ret == address ? "OK":"** Failed **");
				if (ret < 0) break;
				printf ("write %04x: %x", length, ret=write (dsp, buffer, length<<1));
				words_moved += length;
				printf (" -- %s\n", ret == length<<1 ? "OK":"** Failed **");
				for (n=0; n<length; ++n)
						buffer[n] = testpat[i] ? 0x0000:0xffff;
				printf ("read: %x", ret=read (dsp, buffer, length<<1));
				words_moved += length;
				printf (" -- %s\n", ret == length<<1 ? "OK":"** Failed **");
				if (ret < 0) break;
				for (nerr=n=0; n<length; ++n)
						if (buffer[n] != testpat[i]){
								printf (" ** %d error at %04x, val=%04x\n",
										nerr+1, address+n, buffer[n]);
								if (!erradr)
										erradr=address+n;
								++nerr;
						}
				printf ("Verify -- %s\n", !nerr ? "OK":"** Failed **");
				if (nerr>0){
						printf (" ** %d errors, first error at %04x, val=%04x\n",
								nerr, erradr, buffer[erradr-address]);
						ret=-nerr; 
						break;
				}
				
				if (!testpat[i])
						break;
		}
		printf ("** done **\n");

		if (!nerr){
				printf ("** Memtest ** Restoring original data\n");
				printf ("lseek %04x: %x\n", address, ret=lseek (dsp, address, space));
				printf ("write: %x\n", ret=write (dsp, orig, length<<1));
				words_moved += length;
		}else{
				printf ("** Errors, no data restore. **\n");
		}

		g_timer_stop (gtimer);

		{ 
				gdouble dt = g_timer_elapsed (gtimer, NULL);
				printf ("** Memtest has moved %d words in %.2fs (%.1f words per second = %.3fMbps)**\n", 
					(int)words_moved, dt, words_moved/dt, words_moved/dt*2*8/1024/1024
						);
		}

		g_timer_destroy (gtimer);
		g_free (buffer);
		return ret;
}

/* Dump/Debug */
void mini_mem_debugger(){
	unsigned char buffer[0x10000];
	gint32 maxlen = 0x10000;
	struct { 
		guint16 index;
		guint16 length;
		void *buffer;
	} args;

	static char cmd[256];
	char *arg[3];
	gint32 mode, space;
	gint32 address, length, aend, x, y, i;

	mode = 'H';
	space = SRANGER_SEEK_PROG_SPACE;
	address = 0x1500;
	length  = 0x40;

	printf ("\n--- Welcome to the Mini SRanger Debugger, enter 'h' for help ---\n\n");

	do{
		printf ("%s:%s:[%04X]:%04x > ", 
			mode == 'H' ? "HPI":"Kernel",
			space == SRANGER_SEEK_PROG_SPACE ? "PROG" :
			space == SRANGER_SEEK_DATA_SPACE ? "DATA" : 
			space == SRANGER_SEEK_IO_SPACE ? "IO" : "???",
			address, length);
		scanf ("%s;", cmd);
		arg[0] = strtok (cmd, " :,;\t\n\0");
		arg[1] = arg[2] = NULL;
		if (arg[0]){
			arg[1] = strtok (NULL, " :,;\t\n\0");
			if (arg[1])
				arg[2] = strtok (NULL, " :,;\t\n\0");
			switch (*arg[0]){
			case 'h': case 'H': case '?': 
				printf ("*** Mini SRanger Debugger Help ***\n");
				printf ("---\n");
				printf ("Syntax        : mode:space:[address]:length > cmd[:arg1[:arg2]];\n");
				printf ("r             : read length words into buffer from SR address\n");
				printf ("w             : write length words from buffer to SR address\n");
				printf ("w,0xXXXX      : write (hex) word to SR address\n");
				printf ("w,XXXX        : write (dec) word to SR address\n");
				printf ("c[:XX[:YY]]   : clear [set buffer to XX [...YY modulo]]\n");
				printf ("f:w:file      : write buffer dump to file\n");
				printf ("f:r:file      : read buffer dump from file\n");
				printf ("f:y:file      : write words as data table [i y ys] to file\n");
				printf ("f:Y:file      : write long words as data table [i y ys] to file\n");
				printf ("d             : dump length words starting of buffer\n");
				printf ("a:XXXX[:YYYY] : address (hex) [range]\n");
				printf ("l:XXXX        : length (hex)\n");
				printf ("m:[H|K]       : mode H:HPI,K:Kernel\n");
				printf ("s:[P|D|I]     : address spaces are Prog,Data,IO\n");
				printf ("b:adr         : branch to address (Kernel Exec)\n");
				printf ("o:file        : load COFF file\n");
				printf ("t             : run memtest at address/length\n");
				printf ("0/1/2/3       : Set LED off/red/green/orange\n");
				printf ("x             : reset SRanger and load SRkernel\n");
				printf ("q             : quit\n");
				printf ("---\n");
				printf ("Avoid writing to if not for some special reason:\n"
						"0x80...:vectors, 0x100-0x2ff:kernel, 0x1000-0x1022:mbox\n");
				printf ("---\n");
				break;
			case '0': printf ("ioctl: %x (cmd=LED off)\n", ioctl(dsp, SRANGER_IOCTL_W_LEDS, 0)); break; // LED off
			case '1': printf ("ioctl: %x (cmd=LED red)\n", ioctl(dsp, SRANGER_IOCTL_W_LEDS, 1)); break; // LED red
			case '2': printf ("ioctl: %x (cmd=LED green)\n", ioctl(dsp, SRANGER_IOCTL_W_LEDS, 2)); break; // LED green
			case '3': printf ("ioctl: %x (cmd=LED orange)\n", ioctl(dsp, SRANGER_IOCTL_W_LEDS, 3)); break; // LED orange
			case 'x': printf("\nResetting Signal Ranger loading SRkernel\n");
					sr_reset();
					sr_load_SRkernel();
					break;
			case 't': case 'T':
					if (mode == 'K')
							run_mem_test (address, length, space);
					else
							printf ("Sorry, only in Kernel mode\n");
					break;
			case 'r': case 'R':
				if (mode == 'K'){
					printf ("lseek: %lx\n", lseek (dsp, address, space));
					printf ("read: %x\n", (int)read (dsp, buffer, length<<1));
				} else {
					args.index  = address;
					args.length = length<<1;
					args.buffer = &buffer[0];
					printf ("ioctl: %x (HPI move in)\n", ioctl (dsp, SRANGER_IOCTL_HPI_MOVE_INREQUEST, &args));
				}
				break;
			case 'w': case 'W':
				if (mode == 'K'){
					if (arg[1]){
						if (strncmp(arg[1],"0x",2)==0)
							sscanf (arg[1]+2, "%x", &y);
						else
							sscanf (arg[1], "%d", &y);
						*(guint16*)buffer = y;
//						swapshort (&y);
						printf ("lseek: %lx\n", lseek (dsp, address, space));
						printf ("write: %x\n", (int)write (dsp, buffer, 2));
					}else{
						printf ("lseek: %lx\n", lseek (dsp, address, space));
						printf ("write: %x\n", (int)write (dsp, buffer, length<<1));
					}
				} else {
					if (arg[1]){
							printf ("sorry, please use Kernel mode for this!\n");		
					}else{
							args.index  = address;
							args.length = length<<1;
							args.buffer = &buffer[0];
							printf ("ioctl: %x (HPI move out)\n", ioctl (dsp, SRANGER_IOCTL_HPI_MOVE_OUTREQUEST, &args));
					}
				}
				break;
			case 'f': case 'F':
				if (arg[1] && arg[2])
					switch (*arg[1]){
					case 'w': case 'W':
						fdumpbuffer_a0(arg[2], buffer, length<<1, 0, address);
						break;
					case 'y':
						write_iy(arg[2], buffer, length<<1);
						break;
					case 'Y':
						write_iyl(arg[2], buffer, length<<1);
						break;
					case 'r': case 'R':
						printf ("Sorry\n");
						break;
					default: printf ("Bad arguments, sorry.\n"); break;
					}
				else
					printf ("Arguments missing!\n");
				break;
			case 'c': case 'C':
				printf ("Clearing/setting/filling buffer...\n");
				x = 0;
				if (arg[1]) sscanf (arg[1], "%x", &x); 
				if (arg[2]) {
					sscanf (arg[2], "%x", &y);
					for (i=0; i<length<<1; buffer[i]=(x+(i%(y-x)))) ++i;
				} else
					memset (buffer, x, length<<1);
				break;
			case 'd': case 'D': dumpbuffer_a0(buffer, length<<1, 0, address); break;
			case 'a': case 'A':
				if (arg[1]) sscanf (arg[1], "%x", &address); 
				else printf ("Argument missing, syntax: a XXXX\n");  
				if (arg[2]) { sscanf (arg[2], "%x", &aend); length = (aend-address); }
				break;
			case 'b': case 'B':
				if (arg[1]){ sscanf (arg[1], "%x", &x);
					printf ("Kernel Exec @0x%04x\n", x);
					printf ("KERNEL_EXEC ret=%d\n",
						ioctl (dsp, SRANGER_IOCTL_KERNEL_EXEC, (guint32)x));
				} else printf ("Argument missing, syntax: b XXXX\n");  
				break;
			case 'o': case 'O':
				if (arg[1]){
					if (load_coff (arg[1]) < 0)
						printf ("Error while loading COFF <%s>.\n", arg[1]);
				} else printf ("Argument missing, syntax: o path-COFF-File\n"); 
				break;
			case 'l': case 'L':
				if (arg[1]) sscanf (arg[1], "%x", &length);
				else printf ("Argument missing, syntax: l XXXX\n");  
				break;
			case 'm': case 'M':
				if (arg[1]) 
					switch (*arg[1]){
					case 'h': case 'H': mode = 'H'; break;
					case 'k': case 'K': mode = 'K'; break;
					default: printf ("bad address space\n"); break;
					}
				else printf ("Argument missing, syntax: m X\n");  
				break;
			case 's': case 'S':
				if (arg[1]) 
					switch (*arg[1]){
					case 'p': case 'P': space = SRANGER_SEEK_PROG_SPACE; break;
					case 'd': case 'D': space = SRANGER_SEEK_DATA_SPACE; break;
					case 'i': case 'I': space = SRANGER_SEEK_IO_SPACE; break;
					default: printf ("bad address space\n"); break;
					}
				else printf ("Argument missing, syntax: s XXXX\n");  
				break;
			case 'q': case 'Q': printf ("by"); length = -1; break;
			default: 
				printf ("* Invalid command. Type 'h' for help. Do not forget the ';'!\n"); 
				printf ("* <%s><%s><%s>\n", arg[0], arg[1], arg[2]); 
				break;
			}
		}
	}while (length >= 0 && address >= 0 && length < maxlen && address+length <= 0x20000);
	if (length>0)
		printf ("Invalid Length/Address,\n");
	printf ("by.\n"); 
}

/****************************************************************************/
/*                                                                          */
/* MAIN() - Main driver for loader.  Read in options and filename, open     */
/*          COFF file, and call 'cload()'.                                  */
/*                                                                          */
/****************************************************************************/
gint32 main(gint32 argc, char *argv[]){
		gint32  i;
		gint32  files = 0;
		gint32  no_exec = 0;                /* Do not reset, no kernel, no exec after load */
		gchar *usr_prog_name = NULL;
		gchar *watch_file = NULL;         /* file containing symbols for watching */
		GSList *watch_list = NULL;

		need_symbols = TRUE;                  /* TELL LOADER TO READ SYM TABLE  */

		strcpy(devicepath, DEFAULT_DEVICE);      /* Default Device, override by -d /dev/... */

		/*-----------------------------------------------------------------------*/
		/* PROCESS COMMAND LINE ARGUMENTS                                        */
		/*-----------------------------------------------------------------------*/
		for (i = 1; i < argc; ++i){
				char *argp = argv[i];
     
				if (*argp == '-')                      /* OPTIONS                     */
						while (*++argp) 
								switch(*argp){
								case 'B': case 'b': clear_bss = 1; break;
								case 'Q': case 'q': quiet     = 1; break;
								case 'c': uldump = 1; break;
								case 'C': uldump = 2; break;
								case 's': case 'S': simulate  = 1; break;
								case 't': case 'T' : terminalflg=1; break;
								case 'V': ++verbose; case 'v': ++verbose; break;
/*								case 'l': sscanf(argv[++i],"%lx",&reloc); break; */
								case 'X': case 'x': no_exec=1; break;
								case 'd': strcpy(devicepath, argv[++i]); break;
								case 'w': watch_file = g_strdup(argv[++i]); break;
								case 'r': case 'R':
										if(OpenDevice())
												printf("Error: open device failed, sorry exiting.\n");
										else{
												if (simulate)
														printf("Simulation enabled!"
															   " driver connect: yes, LED switch: yes\n"
															   " COFF dump, no download, no DSP real reset.\n");
												printf("\nResetting Signal Ranger loading SRkernel\n");
												sr_reset();
												sr_load_SRkernel();
												printf("\nby.\n");
										}
										exit(0);
								case 'L':
										if(OpenDevice())
												printf("Error: open device failed, sorry exiting.\n");
										else{
												gint32 led, ret;
												sscanf(argv[++i],"%d",&led); 
												led &= 3;
												printf("Setting LED to %d\n", led);
												if ((ret=ioctl(dsp, SRANGER_IOCTL_W_LEDS, led)) < 0)
														printf("Error %s, setting LED to %d\n", strerror(ret), led);
												else
														printf("Done, exiting.\n");
												close(dsp);
										}
										exit(0);
								case 'M': case 'm':
										printf(START_MESSAGE
											   "======================================================================\n");
										if(OpenDevice())
												printf("Error: open device failed, sorry exiting.\n");
										else 
												mini_mem_debugger();
										exit(0);
								case 'E': case 'e':
										printf(START_MESSAGE
											   "======================================================================\n");
										if(OpenDevice())
												printf("Error: open device failed, sorry exiting.\n");
										else{
												gint32 result;
												gint32 address=0;
												sscanf(argv[++i],"%x", &address); 
												printf("Kernel Exec address 0x%04x\n", address);
												if ((result = ioctl (dsp, SRANGER_IOCTL_KERNEL_EXEC, (guint32)address)) < 0)
														fprintf (stderr, "ioctl error (%s): KERNEL_EXEC failed\n", strerror(result));
												else
														printf ("Branch initiated.\n");
												close(dsp);
										}
										exit(0);
								case '?': case 'h': case 'H': case '-':
										printf(START_MESSAGE
											   "======================================================================\n");
										printf("loadusb -[dqvVbclEsrmLth] file.out (COFF2)\n"
											   " default action: COFF2 load and exec at symbol address _c_int00\n"
											   "Device Options:\n"
											   " -d: path to device (default:" DEFAULT_DEVICE ")\n"
											   "COFF load/dump options:\n"
											   " -x: load only, no reset, no SRkernel, no exec\n"
											   " -b: clear_bss\n"
											   " -q: quite, -v: verbose, -V: more verbose\n"
											   " -c: Dump, -C C Dump (dump only, no load)\n"
/*											   " [[-l: relocate 0xNNNNNN]] do not use with SR\n" */
											   "Debug/Testing Options:\n"
											   " -s: simulate only, no real load or reset\n"
											   " -r: reset DSP and load SRkernel, exit\n"
											   " -e address: Exec DSP prog at address, exit\n"
											   " -m: run SRanger memory debugger, no load\n"
											   " -L #no:  Set SRanger LED (#no: off=0, red=1, green=2, orange=3)\n"
											   " -t: run terminal emulator/watch process after loading,\n"
											   "     may be used with -s to avoid loading\n"
/*											   " -w watchfile: use watchfile\n" */
											   " -h: this help, exit\n"
											   " -W: show terms and conditions, exit\n"
											   " \n");
										exit(0);
								case 'W':
										printf(START_MESSAGE
											   "======================================================================\n");
										printf("\n"\
    "This program is free software; you can redistribute it and/or modify\n"\
    "it under the terms of the GNU General Public License as published by\n"\
    "the Free Software Foundation; either version 2 of the License, or\n"\
    "(at your option) any later version.\n"\
    "\n"\
    "This program is distributed in the hope that it will be useful,\n"\
    "but WITHOUT ANY WARRANTY; without even the implied warranty of\n"\
    "MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n"\
    "GNU General Public License for more details.\n"\
    "\n"\
    "You should have received a copy of the GNU General Public License\n"\
    "along with this program; see the file COPYING.  If not, write to\n"\
    "the Free Software Foundation, Inc., 59 Temple Place - Suite 330,\n"\
    "Boston, MA 02111-1307, USA.\n"\
											   "\n");
										exit(0);
								default: continue;
								}
				else{                                   /* FILENAMES                   */
						usr_prog_name = g_strdup(argp);
						files = 1;
				}
		}

		/*-----------------------------------------------------------------------*/
		/* SAY HELLO TO USER AND PROMPT FOR FILENAME IF NOT GIVEN.               */
		/*-----------------------------------------------------------------------*/
		if (!quiet) 
				printf(START_MESSAGE
					   "======================================================================\n");

		if (uldump)
				printf("COFF dump mode only, no download, no DSP reset.\n");

		if (simulate)
				printf("Simulation enabled!"
					   " driver connect: yes, LED switch: yes\n"
					   " COFF dump, no download, no DSP reset.\n");

		if (watch_file)
				watch_list = init_watch_list (watch_file);

		if (!usr_prog_name)
		{
				char *p, fname[256];
				printf("   COFF file [.out]: ");
				fgets(fname, 64, stdin);
				if ((p = strrchr(fname, '\n'))) *p = '\0';
				usr_prog_name = g_strdup (fname);
		}

		/* reset and load SRkernel before? */
		if (!no_exec){
				gint32 retrys = 3;
				if(OpenDevice()){ /* failed ? */
						printf("Error opening SRanger device.\n");
						goto cleanup_and_exit;
				}

				if (simulate)
						printf("Simulation enabled!"
							   " driver connect: yes, LED switch: yes\n"
							   " COFF dump, no download, no DSP real reset.\n");
				printf("\nResetting Signal Ranger loading SRkernel\n");

				do {
						if (sr_reset() < 0){
								if (retrys)
										continue;
								else
										goto cleanup_and_exit;
						}
						
						if (sr_load_SRkernel() < 0){
								if (retrys)
										continue;
								else
										goto cleanup_and_exit;
						}
						break;
				} while (retrys--);
		}

		if (load_coff (usr_prog_name) < 0)
				goto cleanup_and_exit;

		printf ("C Entrypogint32 _c_int00: 0x%04x\n", Address_c_int00);

		/* run program now? */
		if (!no_exec){
				gint32 result;
				printf("Kernel Exec at address 0x%04x\n", Address_c_int00);
				if ((result = ioctl (dsp, SRANGER_IOCTL_KERNEL_EXEC, (guint32)Address_c_int00)) < 0){
						fprintf (stderr, "ioctl error (%s): KERNEL_EXEC failed\n", strerror(result));
						goto cleanup_and_exit;
				}
				else
						printf ("Branch initiated.\n");
		}
				
		/* Start Terminalemulator/Watchprocess ? */
		if (terminalflg)
				terminal();
				
 cleanup_and_exit:
		g_free (usr_prog_name);

		if (watch_file){
				free_watch_list (watch_list);
				g_free (watch_file);
		}

		close (dsp);
		if(verbose) printf("By.\nConnection to DSP closed.\n");
		return 0;
}

/*-----------------------------------------------------------------------*/
/* OPEN THE COFF FILE.  IF THE HOST DISTIGUISHES FILE TYPES, BE SURE     */
/* TO OPEN IT AS A BINARY FILE.                                          */
/*-----------------------------------------------------------------------*/

gint32 load_coff(gchar *prog_file_name){
		gchar *fname=NULL;
		if (!strrchr (prog_file_name, '.'))
				fname = g_strconcat (prog_file_name, ".out", NULL);
		else
				fname = g_strdup (prog_file_name);
				
		if (!(fin = fopen(fname, READ_BIN))){
				printf("\n>> can't open file <%s>\n", fname);  
				g_free (fname);
				return -1; 
		}
		g_free (fname);
	
		if(uldump){
				if (!cload()) { printf("\n>> error dumping file\n"); exit(1); }
				if(uldump==2)
						printf("\n");
				else
						printf("\nUGINT32 Dump OK.\n");
				return 1;
		}
	
		/* if not already open, connect to dsp device */
		if(!dsp)
				if(OpenDevice()){ /* failed ? */
						printf("Error opening SRanger device, exiting.\n");
						return -1;
				}
	
		/*-----------------------------------------------------------------------*/
		/* LOAD THE FILE.  CLOSE IT WHEN FINISHED.                               */
		/*-----------------------------------------------------------------------*/
		if (!cload()) { printf("\n>> error loading file\n"); return -1; }
		fclose(fin);
		
		if(verbose) printf("\nLoading done !\n");
		
		return 0;
}

/****************************************************************************/
/*                                                                          */
/* MEM_WRITE() - Load a buffer of raw data to the target.                   */
/*                                                                          */
/*   THIS FUNCTION HAS BEEN CUSTOMIZED FOR THE SIGNAL RANGER/USB,Linux      */
/*                                                                          */
// unsigned char *buffer;                   /* POINTER TO DATA BUFFER       */
// gint32            nbytes;                   /* NUMBER OF 8-BIT BYTES        */
// T_ADDR         addr;                     /* TARGET DESTINATION ADDRESS   */
// gint32            page;                     /* TARGET DESTINATION PAGE      */
/****************************************************************************/
gint32 
mem_write (guint8 *buffer0, gint32 nbytes, T_ADDR addr, gint32 page)
{
		gint32 i;
		unsigned char *buffer;
		buffer = g_new (unsigned char, nbytes+1);
		for (i=0; i<nbytes-1; i+=2) {
				buffer[i]   = buffer0[i+1];
				buffer[i+1] = buffer0[i];
		}
		
		if (kernel_load > 0)
						kernel_length = nbytes; /* actual length in bytes */
		if (verbose){
				T_ADDR address = addr;
				if (kernel_load > 0){
						address = kernel_load;  /* forced laod address */
						printf("\nKernel Load Modus is active\n");
				}
				printf("\n* Page %02d  Address [%0*ulx] Length %d: *\n",
				       (int)page, (int) (2 * sizeof(T_ADDR)), (int)address, (int)nbytes);

				if (verbose > 1)
						dumpbuffer_a0 (buffer, nbytes, 0, address);
		}

/* Dump only and exit */
		if(uldump){
#if 0
				guint32 value, temp;
				static guint32 lastaddr=0;
				if(!lastaddr && uldump==2){
						lastaddr=addr;
						printf("\nunsigned long uldump[] = {");
				}
				else
						if(uldump == 2 && (lastaddr+4) < addr){
								printf("\n /* Filling: */");
								for(i=0; lastaddr < addr; i++){
										if(!(i & 0x03))
												printf("\n /* [%0*lX]: */ ", 2 * sizeof(T_ADDR), lastaddr);
										printf(" 0x%08lx, ",0L);
										lastaddr += 4;
								}
						}
    
				if(uldump==1)
						printf("\n%d:[%0*lx]:%d:\n", page, 2 * sizeof(T_ADDR), addr, nbytes);
				else
						printf("\n /* Page %02d  Address [%0*lx] Length %d: */", page, 2 * sizeof(T_ADDR), addr, nbytes);
    
				for (i = 0; i < nbytes/4; i++){
						value = 0;
						for (j = 0; j < 4; j++){
								temp = buffer[(i * 4) + j];
								temp = temp << 24;
								value = value >> 8;
								value |= temp;
						}
						if(!(i & 0x03)){
								if(uldump==2)
										printf("\n /* [%0*lX]: */ ", 2 * sizeof(T_ADDR), addr + 4*i);
								else
										printf("\n [%0*lX]:", 2 * sizeof(T_ADDR), addr + 4*i);
						}
						if(uldump==2)
								printf(" 0x%08lx, ",value);
						else
								printf(" %08lx",value);
						lastaddr += 4;
				}
     
				if(uldump==1)
						printf("\n--------------------------------------------------\n");
				else
						printf("\n /*-------------------------------------------------------------------*/\n");
#endif
				goto out;
		}

		/*-----------------------------------------------------------------------*/
		/* CUSTOM CODE HERE TO LOAD Signal Ranger TARGET MEMORY.                 */
		/*-----------------------------------------------------------------------*/
		/* Set page   */
		/* Set nbytes */
		/* Set addr   */
		/* Download Section, buffer[] */

		/* Signal Ranger Code for Linux USB Driver 
		 * using HPIMove for Kernel (at forced addresses)
		 * and K_MOVE otherwise
		 */

		ioctl(dsp, SRANGER_IOCTL_W_LEDS, 1); // LED red

		/* check if we do a special kernel load */
		if (kernel_load > 0){
				gint32 i, nerr;
				unsigned char *verify_buffer;
				struct { 
						guint16 index;
						guint16 length;
						void *buffer;
				} args;
						
				/* using HPI Move to load kernel */
				if (verbose) printf ("HPI Move in kernel transfer mode,\n"
									 " forced target address: 0x%04x\n"
									 " actual length....... : 0x%04x\n",
									 kernel_load, nbytes);

				if (simulate){
						if (verbose) printf ("Simulate Load - STOPPING here\n");
						goto out;
				}

				args.index  = kernel_load; /* address */
				args.length = kernel_length = nbytes; /* actual length in bytes */
				args.buffer = buffer; /* buffer */
				nerr = ioctl (dsp, SRANGER_IOCTL_HPI_MOVE_OUTREQUEST, &args);
				if (verbose) printf ("ioctl HPI_MOVE_OUT: %x\n", nerr);
				if (nerr < 0)
						goto outerr;

				// verify only if address >= 0x0080
				if (kernel_load >= 0x0080){
						verify_buffer = g_new (unsigned char, nbytes);
						args.buffer = verify_buffer;
						memset (verify_buffer, 0xea, sizeof (verify_buffer));
						nerr = ioctl (dsp, SRANGER_IOCTL_HPI_MOVE_INREQUEST, &args);
						if (verbose) printf ("ioctl HPI_MOVE_IN: %x\n", nerr);
								
						for (nerr=i=0; i<nbytes; ++i)
								if (buffer[i] != verify_buffer[i]) 
										++nerr;
								
						if (verbose) printf ("Verify: %d Errors\n", nerr);
								
						g_free (verify_buffer);
						if (nerr > 0)
								goto outerr;
				}
		}else{
				gint32 nerr,i;
				unsigned char *verify_buffer;
				T_ADDR test = addr;
				if (verbose) printf ("Testing for restricted areas, Segement Address Range is 0x%04ulx .. 0x%04ulx [0x%04x]\n", 
									 addr, addr+(nbytes>>1), nbytes);
				if (test < 0x80) { printf ("Restricted area 1 (DSPregs) - STOP.\n"); goto outerr; }
				if (test >= 0x100 && test <= 0x2ff) { printf ("Restricted area 2 (Kernel) - STOP.\n"); return 1; }
				if (test >= 0x1000 && test <= 0x1022) { printf ("Restricted area 3 (MBox) - STOP.\n"); return 1; }
				test += (nbytes>>1);
				if (test < 0x80) { printf ("Restricted area 1 (DSPregs) - STOP.\n"); goto outerr; }
				if (test >= 0x100 && test <= 0x2ff) { printf ("Restricted area 2 (Kernel) - STOP.\n"); goto outerr; }
				if (test >= 0x1000 && test <= 0x1022) { printf ("Restricted area 3 (MBox) - STOP.\n"); goto outerr; }

				if (simulate){
						if (verbose) printf ("Simulate Load - STOPPING here\n");
						goto out;
				}

				if (verbose) printf ("Loading into DATA_SPACE at %04x\n", addr);
				lseek (dsp, addr, SRANGER_SEEK_DATA_SPACE);
 
				if (nbytes > 0x8000){
						printf ("Error, section to large: %04xbytes at %04x\n", nbytes, addr);
				} else {
						printf ("Downloading %04xbytes\n", nbytes);
						write (dsp, buffer, nbytes);
						verify_buffer = g_new (unsigned char, nbytes);
						memset (verify_buffer, 0xea, sizeof (verify_buffer));
						read (dsp, verify_buffer, nbytes);
						for (nerr=i=0; i<nbytes; ++i)
								if (buffer[i] != verify_buffer[i])
										++nerr;
						g_free (verify_buffer);
						if (verbose) printf ("Verify: %d Errors\n", nerr);
						if (nerr > 0)
								goto outerr;
				}
		}

 out:
		g_free (buffer);
		ioctl(dsp, SRANGER_IOCTL_W_LEDS, 2); // LED green
		if (verbose) printf("\nSection done.\n");
		return 1;
 outerr:
		g_free (buffer);
		printf("\nError loading section.\n");
		return 0;
}

/****************************************************************************/
/*                                                                          */
/* LOADER() - Download a loader program into PC31 memory & run it.          */
/*                                                                          */
/****************************************************************************/

gint32 loader()
{
//		printf("No automatic firmware or kernel download."
//			   "Use the -r option to reset and load/boot SR kernel!\n");
//			   "Then load the user application.\n");
		return 1;
}


/****************************************************************************/
/*                                                                          */
/* SET_RELOC_AMOUNT() - Determine relocation amount for each section.       */
/*                                                                          */
/****************************************************************************/
gint32 set_reloc_amount()
{
		gint32 i;
		
		for (i = 0; i<  n_sections; ++i) reloc_amount[i] = reloc;
		return 1;
}


/****************************************************************************/
/*                                                                          */
/* LOOKUP_SYM() - Stub for symbol lookup routine.                           */
/*                                                                          */
/****************************************************************************/
void lookup_sym(indx, sym, aux)
   SYMENT *sym;
   AUXENT *aux;
   gint16 indx;
{
//       if(verbose) printf("LOOKUP:: sym %16s:  0x%08lx\n", sym->_n._n_name, sym->n_value);
}


/****************************************************************************/
/*                                                                          */
/* LOAD_SYMS() - Stub for symbol load routine.  This routine is only called */
/*               if the global flag 'need_symbols' is TRUE.                 */
/*                                                                          */
/****************************************************************************/
gint32 load_syms(need_reloc)
   gint32 need_reloc;
{
   return 1;
}


/****************************************************************************/
/*                                                                          */
/* MYALLOC() - Application version of 'malloc()'.                           */
/* MRALLOC() - Application version of 'realloc()'.                          */
/*                                                                          */
/****************************************************************************/
void *myalloc(size)
   gint32 size;
{
   char *p = (char*)malloc(size);
   if (p) return p;

   printf("\n>> out of memory\n");
   exit(1);
}

void *mralloc(p, size)
   char *p;
   gint32 size;
{
   p = (char*)realloc(p, size);
   if (p) return p;

   printf("\n>> out of memory\n");
   exit(1);
}


/****************************************************************************/
/*                                                                          */
/* LOAD_MSG() - Called by loader to write debug messages.                   */
/*                                                                          */
/****************************************************************************/
void load_msg(a,b,c,d,e,f,g)
char *a;
gint32  b,c,d,e,f,g;
{
   printf(a,b,c,d,e,f,g);
}


/****************************************************************************/
/* CLOCK() - updates the status bar located at the										 */
/* bottom of the terminal display.  The status bar									 */
/* includes date, time and filename fields.  The update							 */
/* rate is approximately 1 Hz																 */
/****************************************************************************/
void __clock(){
  static time_t tim0=0;
  time_t tim;
  gint32 col, row;			/* used to retain current position */

  tim = time(0);
  if( tim != tim0 ){
    tim0=tim;
    col = stdscr->_curx;       	/* remember current position */
    row = stdscr->_cury;
    
    mvaddstr(23,1,"SignalRanger TermEmu/Watch v1.1 (C) PZ * ");
    mvaddstr(23,55,ctime(&tim));
    move(row, col);
    refresh();
  }
}

/****************************************************************************/
/* TERMINAL()  emulates a simple text terminal for the           	    */
/* PC31.  Control character processing has precedence over clock updates.   */
/****************************************************************************/
void terminal()
{
  gint32 key;

  gint32 i;
  /* read this from some "watch-description" file later... */
  struct { char *name; guint32 address; gint32 num; gint32 magic_id; char* fmt; gint32 size;} watch[] = {
                  { "MagVerDatID", 0x4000, 5, 0, " %04X", 2}, 
                  { "State.",   0, 13, 5, " %04X", 2}, 
                  { "AIC-in",  0,  8, 6, " %6d", 2}, 
                  { "AIC-out", 0,  8, 7, " %6d", 2},
                  { "AIC-regGn", 1+3*8,  14, 8, " %6d", 2},

     
                  { "Fifo",    0, 10, 15, " %6d", 2},
                  { "PrbFifo",    0, 10, 16, " %6d", 2},
                  { "Feedback", 0,  9, 9, " %6d", 2},
//                  { "Scan",     0, 32, 11, " %6d", 2},
//                  { "Move",     0, 15, 12, " %6d", 2},
                  { "Probe-S",    0, 4, 13, " %6d", 2},
                  { "Probe-NIF",  4, 6, 13, " %6d", 2},
                  { "Probe-DF",   4+6, 12, 13, " %12d", 4},
                  { "Probe-NX",   4+6+2*6, 4, 13, " %6d", 2},
                  { "Probe-AC",   4+6+2*6+4, 5, 13, " %6d", 2},
                  { "Probe-ST",   4+6+2*6+4+6, 6, 13, " %6d", 2},
/*
     
                  { "FIR-SurF", 0,  14, 10, " %6d", 2},
                  { "FIR-GN", 0,  14, 11, " %6d", 2},
                  { "FIR-C",  0,  14, 12, " %6d", 2},
                  { "FIR-Dyn",0,  14, 13, " %6d", 2},
                  { "FIR-L+", 0,  14, 14, " %6d", 2},
                  { "FIR-R+", 0,  14, 15, " %6d", 2},
 */
//
		  { NULL, 0, 0, 0, NULL, 0}
  };
  guint16 magic[64];
  gint32 swap_flg=0;

#define FB_SPM_MAGIC_ADR 0x4000
#define FB_SPM_MAGIC     0xEE01
  
  
  // now read magic struct data
  lseek (dsp, FB_SPM_MAGIC_ADR, SRANGER_SEEK_DATA_SPACE);
  read (dsp, magic, sizeof (magic)); 
  
  swap_flg = 0;
  if (magic[0] != FB_SPM_MAGIC){
		  swapgu16 (&magic[0]);
		  if (magic[0] != FB_SPM_MAGIC){
				  printf ("Wrong Magic\n");
				  return;
		  }
		  // no swapp all to fix endianess
		  swap_flg = 1;
		  for (i=1; i<64; ++i){
				  if (magic[i])
						  swapgu16 (&magic[i]);
				  else 
						  break;
		  }
  }

  initscr();
//  start_color();
//  init_pair(,,); // Farbe...
    cbreak();
//  echo();
    noecho();
    nonl();
//  intrflush(stdscr, FALSE);
    keypad(stdscr, TRUE);
  clear();
  move(1,1);
  if (watch)
		  printw("Running Terminal Emulator in DSP Memory Watch Mode.");
  else
		  if(verbose) printw("Starting Terminal Emulator! -- waiting for DSP --");

  move(1,1);
  for(;;){ 					/* the emulator loop... */
		  if (watch){
				  for (i=0; watch[i].name; ++i){
						  gint16 value[256];
						  gint32 j;
						  move (3+i, 1);
						  lseek (dsp, watch[i].magic_id ? 
								 magic[watch[i].magic_id]+watch[i].address : watch[i].address,
								 SRANGER_SEEK_DATA_SPACE);
						  read (dsp, value, 2*watch[i].num);
						  printw ("%11s: ", watch[i].name);
						  for (j=0; j<watch[i].num; ++j){
								  switch (watch[i].size){
								  case 2:
										  if (swap_flg)
												  swapshort (&value[j]);
										  printw (watch[i].fmt, value[j]);
										  break;
								  case 4: 
								  {
										  gint32 *val = (gint32*)(&value[j]);
										  if (swap_flg)
												  swaplong (val);
										  printw (watch[i].fmt, *val);
								  }
								  ++j;
								  break;
								  }
						  }
						  printw ("    ");
				  }
				  refresh();
		  }else{
				  if(srqed()){			/* If PC31 posts a request, */
						  key = kee();		/* get the request */
						  
						  if(key < 32){		/* If the request is a ctl char, */
								  if(control(key))	/* dispatch it */
										  break;                /* Ende Terminal / Monitor */
						  }
						  else
								  if(isprint(key)){
										  addch(key);
										  refresh();
								  }
				  }
		  }
		  __clock();
		  usleep (25000); /* save a bit CPU time */
  }
  move(1, 1);
  clear();
  endwin();
  printf("Exiting terminal emulator...\n");
}

void disk_io(){
  gint32  i=0;
  char string[1024];

  switch(kee()){
  case 0 : /* fclose(gint32 handle) */
    close(kee());
    break;
  case 1 : /* fopen(int* filename) */
    i=0;
    while((string[i++]=kee()));
    emit(open(string, O_RDWR));
    break;
  case 2 : /* fcreate(int* filename) */
    i=0;
    while((string[i++]=kee()));
    emit(open(string, O_RDWR ));
    break;
  case 3 : /* fread(gint32 offset, gint32 size, gint32 handle) */
  {
//   gint32 a,b,c,ret;
//   a=kee(); b=kee(); c=kee();
//    ret=read(c,string,b);
//    for(i=0; i<b; i++) store(0x1f400+i+a,string[i]);
//    emit(ret);
  }
    break;
  case 4 : /* fwrite(gint32 offset, gint32 size, gint32 handle) */
  {
//   gint32 a,b,c,ret;
//    a=kee(); b=kee(); c=kee();
//    fetch(0x1f400+i);
//    for(i=0; i<b; i++) string[i]=fetch(0x1f400+i+a);
//    emit(write(c,string,b));
  }
    break;
    
  }
}

/****************************************************************************/
/* CONTROL()  is responsible for dispatching each of								 */
/* the supported control keys.  Control keys have									 */
/* values in the range 0...0x1f.  All other characters							 */
/* are treated as displayable.															 */
/****************************************************************************/
gint32 control(gint32 code)
{
  gint32 x, y;		/* Used to retain cursor position */
  gint32 cursor;		/* Cursor on/off status */
  gint32 key;
//  struct text_info video; /* Used to obtain text attributes */
  switch (code){
  case 0:  /* reset */
    clear();
    move(1,1);
    if(verbose) printw("Reset Terminal Emulator!\n");
    break;
  case 1:		/* TAB to x, y */
    x = kee();  
    y = kee();  
    move(y+1, x+1); 
    break;
  case 2:		/* Clear to end of line */
    clrtoeol();  
    refresh();
    break;
  case 3:		/* Enable MARKed text mode */
//    textcolor(BLACK);
//    textbackground(LIGHTGRAY);
    break;
  case 4:		/* Enable NORMAL text mode */
//    textcolor(WHITE);
//    textbackground(BLUE);
    break;
  case 5:		/* Set current text attribute */
//    textattr(kee()); 
    kee();
    break;
  case 6:		/* Return current text attribute */
//    gettextinfo(&video);
//    emit(video.attribute);
    emit(22);
    break;
  case 7:		/* Sound the bell */
//    printw("\7");
    addstr("-RING-");
    refresh();
    break;
  case 8:		/* Perform a backspace */
    move(stdscr->_cury-1, stdscr->_curx);
    break;
  case 9:
    break;
  case 10:	/* Perform a newline */
    move(stdscr->_cury+1, 1);
    break;
  case 11:
    break;
  case 12:	/* Clear the I/O screen */
    clear();
    refresh();
    break;
  case 13:	/* Perform a carriage return */
    move(stdscr->_cury, 1);
    break;
  case 14: // Bus Master request
  case 15:      /* Exit Terminal */
    return 1;
  case 16:
  case 17:
  case 18:
  case 19:
  case 20:
  case 21:
  case 22:
    break;
  case 23:	/* Enable/disable cursor */
    cursor = kee();
    break;
  case 24:
  case 25:
    break;
  case 26:	/* Return cursor position */
    emit(stdscr->_cury-1);  
    emit(stdscr->_curx-1);  
    break;
  case 27:
    break;
  case 28:	/* Return keyboard status */
    // emit(kbhit());
    nodelay(stdscr, 1);
    if((key=getch()) == ERR)
      emit(0);
    else{
      ungetch(key);
      emit(1);
    }
    nodelay(stdscr, 0);
    break;
  case 29:	/* Echo buffered keystroke */
    emit(getch());
    break;
  case 30:      /* Disk - I/O */
    disk_io();
    break;
  case 31:        /* Exit emulator */
    return 1;
  default:
    break;
  }
  return 0;
}



