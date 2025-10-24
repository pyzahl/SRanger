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

#include "sranger_mk2_ioctl.h"
#include "sranger_mk2_memlayout.h"


#define MK2_POWER_UP_KERNEL_SYM_ReadProg  0x051E
#define MK2_POWER_UP_KERNEL_SYM_ReadMem   0x051E
#define MK2_POWER_UP_KERNEL_SYM_ReadIO    0x0573
#define MK2_POWER_UP_KERNEL_SYM_WriteProg 0x051E
#define MK2_POWER_UP_KERNEL_SYM_WriteMem  0x051E
#define MK2_POWER_UP_KERNEL_SYM_WriteIO   0x0573


#define DEFAULT_DEVICE "/dev/sranger_mk2_0"
#define START_MESSAGE "COFF2 Loader/Debugger for Signal Ranger MK2/USB-2.0\n" \
	"20080311 Version 0.30, Copyright (C) 2002-2008 Percy Zahl\n"		\
	"Loadusb comes with ABSOLUTELY NO WARRANTY; for details type `loadusb -W'.\n" \
	"This is free software, and you are welcome to redistribute it\n" \
	"under certain conditions; type `loadusb -W' for details.\n"

gint32 load_coff ();
void terminal ();
gint32 control (gint32 code);

gint32 dsp=0;

gint32 previous_sec;
char devicepath[256];

guint32 cl_lower, cl_upper, cl_nbytes;

#if MSDOS
#define READ_BIN "rb"
#else
#define READ_BIN "r"
#endif

#define BYTE unsigned char

/*--------------------------------------------------------------------------*/
/* LOADER DEFINITIONS                                                       */
/*--------------------------------------------------------------------------*/

unsigned long reloc  = 0;                 /* RELOCATION AMOUNT              */
gint32        no_vectors = 0;              /* skip load of vector section at 0x100  */
gint32        quiet  = 0;                 /* NO BANNER                      */
gint32        uldump = 0;                 /* generate ULONG Dump            */
gint32        simulate = 0;               /* no loading or rest, simulate only */
gint32        f_proceed = 0;              /* skip bad placed section and force to proceed */
gint32        kernel_load = 0;            /* SRkernel load mode             */
gint32        kernel_length = 0;          /* used to return SRkernel length */
gint32        terminalflg = 0;            /* Start Terminalemulator         */

extern gint32 Address_c_int00;            /* Entry Point                        */




/* Dump Utilitys */
void dumpvectors(unsigned char *buffer, int size, int a0){
	int i,j,in,trap;
	in=size;
	trap=0;
	for(i=0; i<in;){
		printf("Trap #%2d @ %06X:",trap++,(i>>1)+a0);
		for(j=0; (j<4) && i<size; ++j, i+=2)
			printf(" %02x%02x ", buffer[i], buffer[i+1]);
		printf("\n");
	}
}

void dumpbuffer(unsigned char *buffer, int size, int i0){
	int i,j,in;
	in=size;
	for(i=i0; i<in; i+=16){
		printf("%06X:",i>>1);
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

void dumpbuffer_a0(unsigned char *buffer, int size, int i0, int a0, int sm){
	int i,j,in;
	in=size;
	for(i=i0; i<in; i+=16){
		printf("%06X:%04X:",sm=='W'?(i>>1)+a0 : ((i>>1)+a0) << 1, sm=='W'?(i>>1) : ((i>>1)) << 1);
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

void fdumpbuffer_a0(char *fname, unsigned char *buffer, int size, int i0, int a0){
	int i,j,in;
	FILE *fd;
	in=size;
	fd = fopen (fname, "w");
	for(i=i0; i<in; i+=16){
		fprintf(fd, "%06X:",(i>>1)+a0);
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

void swapshort(guint16 *addr)
{
	guint16 temp1,temp2;

	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

void swaplong (guint32 *addr){
	guint32 temp1, temp2, temp3, temp4;
 
	temp1 = (*((guint32*)addr))       & 0xFF;
	temp2 = ((*((guint32*)addr)) >> 8)  & 0xFF;
	temp3 = ((*((guint32*)addr)) >> 16) & 0xFF;
	temp4 = ((*((guint32*)addr)) >> 24) & 0xFF;
	
	*addr = (temp1 << 24) | (temp2 << 16) | (temp3 << 8) | temp4;
}

void write_iy(char *fname, unsigned char *buffer, int size){
	int i;
	FILE *fd;
	fd = fopen (fname, "w");
	for(i=0; i<size; i+=2){
		short y,sy;
		y = sy = *(gint16*)(&buffer[i]);
		swapshort (&sy);
		fprintf(fd, "%d %d %d\n", i>>1, y, sy);
	}
	fclose (fd);
} 

void write_iyl(char *fname, unsigned char *buffer, int size){
	int i;
	FILE *fd;
	fd = fopen (fname, "w");
	for(i=0; i<size; i+=4){
		long y,sy;
		y = sy = *(long*)(&buffer[i]);
		swaplong (&sy);
		fprintf(fd, "%d %ld %ld\n", i>>2, y, sy);
	}
	fclose (fd);
} 

/* Dump Diff Utility */
void diffbuffer(unsigned char *buffer1, unsigned char *buffer2, int size, int i0, int diff){
	int i,j,in,dflg=1;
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
int diffbuf(unsigned char *buffer1, unsigned char *buffer2, int size, int i0){
	int i;
	for(i=i0; i<size; i++)
		if(buffer1[i] != buffer2[i])
			return(i+1);
	return 0;
}

int OpenDevice(){
	if((dsp = open(devicepath, O_RDWR)) == 0){
		printf("Can´t open %s - no permissions ?\n", devicepath);
		if (simulate){
			printf("Info: But will proceed without, as MK2 load simulation mode is requested.\n");
			return 0;
		} else 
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
			if (simulate){
				dsp = 0;
				printf("Info: But will proceed without, as MK2 load simulation mode is requested.\n");
				return 0;
			}
			return -1;
		}
		if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_VENDOR, (unsigned long)&vendor)) < 0){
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
		if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_PRODUCT, (unsigned long)&product)) < 0){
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
		if (vendor == 0x1612){
			switch (product){
			case 0x0100:
				printf("--> B.Paillard, Signal Ranger MK2  ** Beta Version **\n\n");
				printf("--> Checking DSP status...........: ioctl result=%d \n", ioctl(dsp, SRANGER_MK2_IOCTL_DSP_STATE_GET, &ret));
				printf("--> Current DSP state is..........: %d\n", ret);
				if (ret == 1)
					printf("--> DSP ready, setting HPI to fast: ioctl result=%x\n", ioctl(dsp, SRANGER_MK2_IOCTL_SPEED_FAST, 0));
				else
					printf("--> Error: DSP not ready, crashed?\n");
				break;
			default:
				printf("--> B.Paillard, unkown product\n\n");
				break;
			}
		}else{
			printf("unkown vendor, only SignalRanger-MK2 with this tool, exiting\n\n");
			close(dsp);
			dsp = 0;
			return -1;
		}
	}
	return 0;
}

int run_mem_test (int address, int length, int space){
	unsigned short testpat[] = { 0xffff, 0xff00, 0x00ff, 0x0ff0, 0xf00f,
				     0x1234, 0x6789, 0xabcd, 0x01ef, 0x3456,
				     0x1133, 0x3311, 0x55ee, 0xee55, 0x6677,
				     0x0ee0, 0x7711, 0x0815, 0x1313, 0x1111,
				     0x0001, 0x0010, 0x0100, 0x1000,
				     0x0002, 0x0020, 0x0200, 0x2000,
				     0x0004, 0x0040, 0x0400, 0x4000,
				     0x0008, 0x0080, 0x0800, 0x8000,
				     0xfffe, 0xffef, 0xfeff, 0xefff,
				     0x0000 };
	int i,n,ret=0,nerr=0,erradr=0;
	unsigned short *buffer, *orig;

	GTimer *gtimer=NULL;
	unsigned long words_moved=0;

	switch (space){
	case SRANGER_MK2_SEEK_PROG_SPACE: break;
	case SRANGER_MK2_SEEK_DATA_SPACE: break;
	default: return -1;
	}

	orig = g_new (unsigned short, length * sizeof(unsigned short));
	buffer = g_new (unsigned short, length * sizeof(unsigned short));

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
		printf (" -- %s\n", !ret ? "OK":"** Failed **");
		for (n=0; n<length; ++n)
			buffer[n] = testpat[i] ? 0x0000:0xffff;
		printf ("read: %x", ret=read (dsp, buffer, length<<1));
		words_moved += length;
		printf (" -- %s\n", !ret ? "OK":"** Failed **");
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
		printf ("** Memtest has moved %ld words in %.2fs (%.1f words per second = %.3fMbps)**\n", 
			words_moved, dt, words_moved/dt, words_moved/dt*2*8/1024/1024
			);
	}

	g_timer_destroy (gtimer);
	g_free (buffer);
	return ret;
}

#define DATAFIFO_MASK ((1<<12)-1)
#define BZ_MAX_CHANNELS 16
gint32 bz_last[BZ_MAX_CHANNELS];
int bz_byte_pos;
double bz_scale;
gint32 bz_dsp_srcs;
gint32 bz_dsp_ns;
guint32 bz_push_mode;
int bz_statistics[5];
int fifo_block;
int xindexx=0;
int yindexy=0;

int _norm(gint32 x){
	if (x != 0){
		int i=0;
		if (x<0) x=-x;
		while ((x & 0x40000000) == 0  && i < 32) { x <<= 1; ++i; }
		return i;
	} else return 32;
}

void check_and_swap (gint32 *_data) {
	gint32 x, temp0, temp1, temp2, temp3;
	gchar  x32[4];
	
	x = *_data;
	temp0 = (x)       & 0xFF;
	temp1 = (x >> 8)  & 0xFF;
	temp2 = (x >> 16) & 0xFF;
	temp3 = (x >> 24) & 0xFF;
	
	x32[0] = temp2;
	x32[1] = temp3;
	x32[2] = temp0;
	x32[3] = temp1;
	
	*_data = *((gint32*)x32);
}

int bz_unpack (int i, gint32 *fifo_l, int *_fi, int *_count){
	int bits_mark[4] = { 32, 10, 18, 26 };
	union { gint32 l; guint32 ul; } x;
	union { gint32 l; guint32 ul; } delta;
	int bits;

	int fi, count;
	fi = *_fi;
	count = *_count;

	// manage swap, fi and count here!

	if (bz_byte_pos == 0)
		check_and_swap (&fifo_l[fi>>1]);

	x.l = fifo_l[fi>>1];

	switch (bz_byte_pos){
	case 0:  bits = bits_mark[(x.ul & 0xC0000000UL)>>30]; break;
	case 1:  bits = bits_mark[(x.ul & 0x00C00000UL)>>22]; break;
	case 2:  bits = bits_mark[(x.ul & 0x0000C000UL)>>14]; break;
	default: bits = bits_mark[(x.ul & 0x000000C0UL)>> 6]; break;
	}
	
	printf ("BZ_UNPACK(%6x,%6d) [%4d, %4d, %d] bits=%2d @ pos=%d x.ul=%08x ",fi,count,xindexx, yindexy, i, bits, bz_byte_pos, x.ul);
	switch (bits){
	case 26: // 8 bit package, 6 bit data
		++bz_statistics[0];
		bz_push_mode = 0xC0;
		switch (bz_byte_pos){
		case 0:  delta.ul = (x.ul & 0x3f000000) <<  2; delta.l >>= 26; bz_byte_pos=1; break;
		case 1:  delta.ul = (x.ul & 0x003f0000) << 10; delta.l >>= 26; bz_byte_pos=2; break;
		case 2:  delta.ul = (x.ul & 0x00003f00) << 18; delta.l >>= 26; bz_byte_pos=3; break;
		default: delta.ul = (x.ul & 0x0000003f) << 26; delta.l >>= 26; bz_byte_pos=0; fi+=2; fi&=DATAFIFO_MASK; count+=2; break;
		}
		bz_last[i] += delta.l;
		break;
	case 18: // 16 bit package, 14 bit data
		++bz_statistics[1];
		bz_push_mode = 0x80;
		switch (bz_byte_pos){
		case 0:  delta.ul = (x.ul & 0x3fff0000) <<  2; delta.l >>= 18; bz_byte_pos=2; break;
		case 1:  delta.ul = (x.ul & 0x003fff00) << 10; delta.l >>= 18; bz_byte_pos=3; break;
		case 2:  delta.ul = (x.ul & 0x00003fff) << 18; delta.l >>= 18; bz_byte_pos=0; fi+=2; fi&=DATAFIFO_MASK; count+=2; break;
		default: delta.ul = (x.ul & 0x0000003f) << 26; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" ... 3: x.ul=%08x", x.ul);
			delta.ul |= (x.ul & 0xff000000) >>  6; delta.l >>= 18; bz_byte_pos=1; break;
		}
		bz_last[i] += delta.l;
		break;
	case 10: // 24 bit package, 22 bit data
		++bz_statistics[2];
		bz_push_mode = 0x40;
		switch (bz_byte_pos){
		case 0:  delta.ul = (x.ul & 0x3fffff00) <<  2; delta.l >>= 10; bz_byte_pos=3; break;
		case 1:  delta.ul = (x.ul & 0x003fffff) << 10; delta.l >>= 10; bz_byte_pos=0; fi+=2; fi&=DATAFIFO_MASK; count+=2; break;
		case 2:  delta.ul = (x.ul & 0x00003fff) << 18; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" ... 2: x.ul=%08x", x.ul);
			delta.ul |= (x.ul & 0xff000000) >> 14; delta.l >>= 10; bz_byte_pos=1; break;
		default: delta.ul = (x.ul & 0x0000003f) << 26; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" ... 3: x.ul=%08x", x.ul);
			delta.ul |= (x.ul & 0xffff0000) >>  6; delta.l >>= 10; bz_byte_pos=2; break;
		}
		bz_last[i] += delta.l;
		break;
	default: // 40bit package, full 32 bit data, 6 spare uinused bits, byte aligned. ...0x00ffffffff...
		switch (bz_byte_pos){
		case 0:  delta.ul = (x.ul & 0x00ffffff) <<  8; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			bz_push_mode = (x.ul & 0xff000000) >> 24;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" bzp=%02x ... 0: x.ul=%08x", bz_push_mode, x.ul);
			delta.ul |= (x.ul & 0xff000000) >> 24; bz_byte_pos=1; break;
		case 1:  delta.ul = (x.ul & 0x0000ffff) << 16; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			bz_push_mode = (x.ul & 0x00ff0000) >> 16;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" bzp=%02x ... 1: x.ul=%08x", bz_push_mode, x.ul);
			delta.ul |= (x.ul & 0xffff0000) >> 16; bz_byte_pos=2; break;
		case 2:  delta.ul = (x.ul & 0x000000ff) << 24; fi+=2; fi&=DATAFIFO_MASK; count+=2;
			bz_push_mode = (x.ul & 0x0000ff00) >> 8;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" bzp=%02x ... 2: x.ul=%08x", bz_push_mode, x.ul);
			delta.ul |= (x.ul & 0xffffff00) >>  8; bz_byte_pos=3; break;
		default:  	 
			bz_push_mode = (x.ul & 0x000000ff);
			fi+=2; fi&=DATAFIFO_MASK; count+=2;
			check_and_swap (&fifo_l[fi>>1L]);
			x.l = fifo_l[fi>>1L];
//			printf (" bzp=%02x ... 3: x.ul=%08x", bz_push_mode, x.ul);
			delta.ul = x.ul; fi+=2; fi&=DATAFIFO_MASK; count+=2; bz_byte_pos=0; break;
		}
		switch (bz_push_mode){
		case 0: 
			++bz_statistics[3];
			bz_last[i] = delta.l;
			break; // normal 32 operation
		case 1:
			++bz_statistics[4];
			bz_last[i=0] = delta.l;
			break; // special mode 1 "START", put to index 0!
		default: break;
		}
		break;
	}

	printf ("[bzp=%02x] delta.l=%08x (%6g) N[%d] ==> %08x = %6g\n", bz_push_mode, delta.l, (double)delta.l, _norm(delta.l), bz_last[i], (double)bz_last[i]);

	*_fi = fi;
	*_count = count;

	return bz_last[i];
}



/* Dump/Debug */
void mini_mem_debugger(){
	unsigned char buffer[0x100000];
	gint32 buffer32_copy[0x10000];
	float buffer_flt_unpacked[0x5000];
	int maxlen = 0x100000;
	struct { 
		guint16 index;
		guint16 length;
		void *buffer;
	} args;
	struct {
		guint32 branch_address;
		guint32 transfer_address;
		guint16 nb_words;
		guint16 error_code;
		guint16 data[256];
	} mbox;

	static char cmd[256];
	char *arg[5];
	gint32 mode, space, size_mode;
	gint32 address, length, aend, x, y, i;

	i=0;
	size_mode = 'W';  // Words or Bytes for adress & length
	mode = 'H';       // HPI mode per default
	space = SRANGER_MK2_SEEK_PROG_SPACE;
	address = 0x1000; // default place
	length  = 0x40;   // and length

	printf ("\n--- Welcome to the Mini Sranger_Mk2 Debugger, enter 'h' for help ---\n\n");

	do{
		printf ("%s:%s:%s[%08X]:%04x > ", 
			mode == 'H' ? "HPI": mode == 'K' ? "KernelHS":"KernelMB",
			space == SRANGER_MK2_SEEK_PROG_SPACE ? "PROG" :
			space == SRANGER_MK2_SEEK_DATA_SPACE ? "DATA" : 
			space == SRANGER_MK2_SEEK_IO_SPACE ? "IO" : "???",
			size_mode == 'W' ? "Words":"Bytes",
			size_mode == 'W' ? address:address<<1, 
			size_mode == 'W' ? length:length<<1);
		scanf ("%s;", cmd);
		arg[0] = strtok (cmd, " :,;\t\n\0");
		arg[1] = arg[2] = arg[3] = arg[4] = arg[5] = NULL;
		if (arg[0]){
			arg[1] = strtok (NULL, " :,;\t\n\0");
			if (arg[1]){
				arg[2] = strtok (NULL, " :,;\t\n\0");
				if (arg[2]){
					arg[3] = strtok (NULL, " :,;\t\n\0");
					if (arg[3]){
						arg[4] = strtok (NULL, " :,;\t\n\0");
						if (arg[4])
							arg[5] = strtok (NULL, " :,;\t\n\0");
					}
				}
			}
			switch (*arg[0]){
			case 'h': case 'H': case '?': 
				printf ("*** Mini Sranger_Mk2 Debugger Help ***\n");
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
				printf ("a:XXXX[:YYYY] : address (hex, 32bit) [range]\n");
				printf ("l:XXXX        : length (hex)\n");
				printf ("m:[H|K|M]     : mode H:HPI,K:Kernel HS pipe, M:Kernel MBox\n");
				printf ("s:[P|D|I]     : address spaces are Prog,Data,IO\n");
				printf ("z:[W|B]       : size mode: adress/length in word or byte count\n");
				printf ("b:adr         : branch to address (Kernel Exec)\n");
				printf ("o:file        : load COFF file\n");
				printf ("t             : run memtest at address/length\n");
				printf ("j:nch[:fname:nx:ny:ch] : bz_unpack_buffer w optional dump as .flt image file assuming nx,ny using channel ch\n");
				printf ("0/1/2/3       : Set LED off/red/green/orange\n");
				printf ("x             : reset Sranger_Mk2, no kernel load\n");
				printf ("e             : set HPI speed fast\n");
				printf ("E             : set HPI speed slow\n");
				printf ("$,%%           : get DSP state, %%: set to 1\n");
				printf ("#             : get USB error count\n");
				printf ("!             : abort kernel op\n");
				printf ("*             : HPI Int DSP Kernel op\n");
				printf ("q             : quit\n");
				printf ("---\n");
				printf ("Avoid writing to if not for some special reason:\n"
					"0x80...:vectors, 0x100-0x2ff:kernel, 0x1000-0x1022:mbox\n");
				printf ("---\n");
				break;
			case '0': printf ("ioctl: %x (cmd=LED off)\n", ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, 0)); break; // LED off
			case '1': printf ("ioctl: %x (cmd=LED red)\n", ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, 1)); break; // LED red
			case '2': printf ("ioctl: %x (cmd=LED green)\n", ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, 2)); break; // LED green
			case '3': printf ("ioctl: %x (cmd=LED orange)\n", ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, 3)); break; // LED orange
			case 'e': printf ("ioctl: %x (cmd=HPI speed fast)\n", ioctl(dsp, SRANGER_MK2_IOCTL_SPEED_FAST, 0)); break;
			case 'E': printf ("ioctl: %x (cmd=HPI speed slow)\n", ioctl(dsp, SRANGER_MK2_IOCTL_SPEED_SLOW, 0)); break;
			case '!': printf ("ioctl: %x (cmd=abort kernel op)\n", ioctl(dsp, SRANGER_MK2_IOCTL_ABORT_KERNEL_OP, 0)); break;
			case '*': printf ("ioctl: %x (cmd=HPI Int kernel op)\n", ioctl(dsp, SRANGER_MK2_IOCTL_INTERRUPT_DSP_FROM_HPI, 0)); break;

			case '$': 
				i=99;
				printf ("ioctl: %x (cmd=query DSP state)\n", ioctl(dsp, SRANGER_MK2_IOCTL_DSP_STATE_GET, &i));
				printf ("Current DSP state is %d.\n", i);
				break;
			case '%': 
				printf ("ioctl: %x (cmd=set DSP state)\n", ioctl(dsp, SRANGER_MK2_IOCTL_DSP_STATE_SET, 1));
				break;
			case '#': 
				i=-1;
				printf ("ioctl: %x (cmd=query DSP USB error count)\n", ioctl(dsp, SRANGER_MK2_IOCTL_ERROR_COUNT, &i));
				printf ("Current DSP USB error count is %d.\n", i);
				break;
			case 'x': printf("\nResetting Signal Ranger (no load of kernel)\n");
				sr_reset();
//					sr_load_SRkernel();
				break;
			case 't': case 'T':
				if (mode == 'K')
					run_mem_test (address, length, space);
				else
					printf ("Sorry, only in Kernel mode\n");
				break;
			case 'r': case 'R':
				switch (mode){
				case 'K':
					printf ("lseek: %lx\n", lseek (dsp, address, space));
					printf ("read: %lx\n", read (dsp, buffer, length<<1));
					break;
				case 'T':
					if (length > 0x100) { 
						printf ("Limiting length to 256 words.\n");
						length = 0x100;
					}
					mbox.branch_address   = MK2_POWER_UP_KERNEL_SYM_ReadMem; // K_Read
					mbox.transfer_address = address;
					mbox.nb_words = length;
					mbox.error_code = 1;
					memset (&mbox.data[0], 0, 256);
					printf ("ioctl: %x (Kernel MBOX move in)\n", ioctl (dsp, SRANGER_MK2_IOCTL_MBOX_K_READ, &mbox));
					memcpy (&buffer[0], &mbox.data[0], length);
					break;
				default:
					args.index  = address;
					args.length = length<<1;
					args.buffer = &buffer[0];
					printf ("ioctl: %x (HPI move in)\n", ioctl (dsp, SRANGER_MK2_IOCTL_HPI_MOVE_INREQUEST, &args));
					break;
				}
				break;
			case 'w': case 'W':
				switch (mode){
				case 'K':
					if (arg[1]){
						if (strncmp(arg[1],"0x",2)==0)
							sscanf (arg[1]+2, "%x", &y);
						else
							sscanf (arg[1], "%d", &y);
						*(unsigned short*)buffer = y;
//						swapshort (&y);
						printf ("lseek: %lx\n", lseek (dsp, address, space));
						printf ("write: %lx\n", write (dsp, buffer, 2));
					}else{
						printf ("lseek: %lx\n", lseek (dsp, address, space));
						printf ("write: %lx\n", write (dsp, buffer, length<<1));
					}
					break;
				case 'T':
					if (length > 0x100) { 
						printf ("Limiting length to 256 words.\n");
						length = 0x100;
					}
					mbox.branch_address   = MK2_POWER_UP_KERNEL_SYM_WriteMem; // K_Write
					mbox.transfer_address = address;
					mbox.nb_words = length;
					mbox.error_code = 2;
					memset (&mbox.data[0], 0, 256);
					memcpy (&mbox.data[0], &buffer[0], length);
					printf ("ioctl: %x (Kernel MBOX move out)\n", ioctl (dsp, SRANGER_MK2_IOCTL_MBOX_K_WRITE, &mbox));
					break;
				default:
					if (arg[1]){
						printf ("sorry, please use Kernel mode for this!\n");		
					}else{
						args.index  = address;
						args.length = length<<1;
						args.buffer = &buffer[0];
						printf ("ioctl: %x (HPI move out)\n", ioctl (dsp, SRANGER_MK2_IOCTL_HPI_MOVE_OUTREQUEST, &args));
					}
					break;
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
			case 'd': case 'D': dumpbuffer_a0(buffer, length<<1, 0, address, size_mode); break;
			case 'j': {
				FILE *f_flt=NULL;
				int nch, nx, ny, ch;
				printf ("BZ_UNPACK\n");
				if (arg[1]) { sscanf (arg[1], "%d", &nch); }
				else nch=1;
				if (arg[5]) { sscanf (arg[5], "%d", &ch); }
				else ch=1;
				if (arg[2]){
					printf ("Save Channel %d to .flt File: %s\n", ch, arg[2]);
					f_flt = fopen (arg[2], "w");
				}
				if (arg[3]) { sscanf (arg[3], "%d", &nx); }
				else nx=1;
				if (arg[4]) { sscanf (arg[4], "%d", &ny); }
				else ny=1;
				printf ("BZ_UNPACK buffer/length with #channels = %d [%d,%d]\n\n", nch, nx,ny);
				bz_byte_pos = 0;
				for (i=0; i<BZ_MAX_CHANNELS; ++i) bz_last[i]=0;
				for (i=0; i<5; ++i) bz_statistics[i]=0;
				memcpy ((void*)buffer32_copy, (void*)buffer, length<<1);
				{
					gint32 x, xi=0;
					int fi=0; 
					int count=0;
					int j;
					*(guint32*)(&buffer_flt_unpacked[xi++]) = ny << 16 | nx;
					do {
						for (j=1; j<=nch; ++j){
							x = bz_unpack (j, buffer32_copy, &fi, &count);
							switch (bz_push_mode){
							case 0: break; // 40:32 bit full data coming in - OK, proceed.
							case 1: { // decode START package and start over
								int bz_dsp_ns   =  x & 0xffff;
								int bz_dsp_srcs = (x >> 16) & 0xffff;
								double bz_scale = 1./(double)bz_dsp_ns;
								--j;
								printf ("FIFO read: START_PACKAGE! ns=%d, srcs=%x\n", bz_dsp_ns, bz_dsp_srcs);
							} continue;
							case 0x3f:
								printf ("FIFO read: AS 0x3F END MARK DETECTED (should not get there, ERROR??)\n");
							default: break;
							}
							if (j == ch)
								buffer_flt_unpacked[xi++] = (float)x;
						}
					} while (count < length);
					printf ("Statistics: 8:6# %d, 16:14# %d, 24:22# %d, 40:32# %d, S: %d\n", 
						bz_statistics[0],bz_statistics[1],bz_statistics[2],
						bz_statistics[3],bz_statistics[4]);
					printf ("Unpacked words: %d = 0x%x, xi=%d", count, count, xi);
					if (f_flt){
						fwrite ((void*)buffer_flt_unpacked, sizeof(float), xi, f_flt);
						fclose (f_flt);
					}
				}}
				break;
			case 'a': case 'A':
				if (arg[1]) { sscanf (arg[1], "%x", &address); address=size_mode=='W'?address:address>>1; }
				else printf ("Argument missing, syntax: a XXXX\n");  
				if (arg[2]) { 
					sscanf (arg[2], "%x", &aend); 
					aend=size_mode=='W'?aend:aend>>1;
					length = (aend-address); 
				}
				break;
			case 'b': case 'B':
				if (arg[1]){ sscanf (arg[1], "%x", &x);
					printf ("KERNEL_EXEC ret=%d\n",
						ioctl (dsp, SRANGER_MK2_IOCTL_KERNEL_EXEC, (unsigned long)x));
				} else printf ("Argument missing, syntax: b XXXX\n");  
				break;
			case 'o': case 'O':
				if (arg[1]){
					if (load_coff (arg[1]) < 0)
						printf ("Error while loading COFF <%s>.\n", arg[1]);
				} else printf ("Argument missing, syntax: o path-COFF-File\n"); 
				break;
			case 'l': case 'L':
				if (arg[1]) {
					sscanf (arg[1], "%x", &length);
					length=size_mode=='W'?length:length>>1;
				}
				else printf ("Argument missing, syntax: l XXXX\n");  
				break;
			case 'm': case 'M':
				if (arg[1]) 
					switch (*arg[1]){
					case 'h': case 'H': mode = 'H'; break;
					case 'k': case 'K': mode = 'K'; break;
					case 't': case 'T': mode = 'T'; break;
					default: printf ("invalid transfer mode, modes: [H,K,P] \n"); break;
					}
				else printf ("Argument missing, syntax: m [hkp]\n");  
				break;
			case 's': case 'S':
				if (arg[1]) 
					switch (*arg[1]){
					case 'p': case 'P': space = SRANGER_MK2_SEEK_PROG_SPACE; break;
					case 'd': case 'D': space = SRANGER_MK2_SEEK_DATA_SPACE; break;
					case 'i': case 'I': space = SRANGER_MK2_SEEK_IO_SPACE; break;
					default: printf ("bad address space, spaces: [P,D,I]\n"); break;
					}
				else printf ("Argument missing, syntax: s [pdi]\n");  
				break;
			case 'z': case 'Z':
				if (arg[1]) 
					switch (*arg[1]){
					case 'w': case 'W': size_mode = 'W'; break;
					case 'b': case 'B': size_mode = 'B'; break;
					default: printf ("invalid size mode, modes: [W,B] \n"); break;
					}
				else printf ("Argument missing, syntax: z [wb]\n");  
				break;
			case 'q': case 'Q': printf ("by"); length = -1; break;
			default: 
				printf ("* Invalid command. Type 'h' for help. Do not forget the ';'!\n"); 
				printf ("* <%s><%s><%s>\n", arg[0], arg[1], arg[2]); 
				break;
			}
		}
	}while (length >= 0 && address >= 0 && length < maxlen && address+length <= 0x1000000);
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
int main(int argc, char *argv[]){
	int  i;
	int  files = 0;
	int  no_exec = 0;                /* Do not reset, no kernel, no exec after load */
	gchar *usr_prog_name = NULL;
	gchar *watch_file = NULL;         /* file containing symbols for watching */
	GSList *watch_list = NULL;

	cl_lower = cl_upper = cl_nbytes = 0;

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
				case 'f': case 'F': f_proceed = 1; break;
				case 't': case 'T' : terminalflg=1; break;
				case 'V': ++verbose; case 'v': ++verbose; break;
/*								case 'l': sscanf(argv[++i],"%lx",&reloc); break; */
				case 'X': case 'x': no_exec=1; break;
				case 'Y': case 'y': no_vectors=1; break;
				case 'd': strcpy(devicepath, argv[++i]); break;
				case 'w': watch_file = g_strdup(argv[++i]); break;
				case 'r': case 'R':
					if(OpenDevice())
						printf("Error: open device failed, sorry exiting.\n");
					else{
						if (simulate){
							printf("Simulation enabled! No Reset now.\n"
							       " driver connect: yes, LED switch: yes\n"
							       " COFF dump, no download, no DSP real reset.\n");
						} else {
							printf("\nResetting Signal Ranger loading SRkernel\n");
							sr_reset();
							sr_load_SRkernel();
							printf("\nby.\n");
						}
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
						if (!simulate){
							if ((ret=ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, led)) < 0)
								printf("Error %s, setting LED to %d\n", strerror(ret), led);
							else
								printf("Done, exiting.\n");
							close(dsp);
						}
					}
					exit(0);
				case 'M': case 'm':
					printf(START_MESSAGE
					       "======================================================================\n");
					if(simulate){
						printf("Sorry, no memory debugger in simulation mode.\n");
						exit (0);
					}
					if(OpenDevice())
						printf("Error: open device failed, sorry exiting.\n");
					else 
						mini_mem_debugger();
					exit(0);
				case 'E': case 'e':
					printf(START_MESSAGE
					       "======================================================================\n");
					if(simulate){
						printf("Sorry, execute in simulation mode.\n");
						exit (0);
					}
					if(OpenDevice())
						printf("Error: open device failed, sorry exiting.\n");
					else{
						gint32 result=0;
						gint32 address=0;
						sscanf(argv[++i],"%x", &address); 
						printf("Kernel Exec address 0x%06x -- NOT SUPPORTED -- \n", address);
						if ((result = ioctl (dsp, SRANGER_MK2_IOCTL_KERNEL_EXEC, (unsigned long)address)) < 0)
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
					       " -y: skip vector section at 0x100\n"
					       " -b: clear_bss\n"
					       " -q: quite, -v: verbose, -V: more verbose: -v -v -v (2x -v: Dump Traps, Symbols, 3x -v: Dump buffers)\n"
					       " -c: Dump, -C C Dump (dump only, no load)\n"
/*											   " [[-l: relocate 0xNNNNNN]] do not use with SR\n" */
					       "Debug/Testing Options:\n"
					       " -s: simulate only, no real load or reset\n"
					       " -f: force proceed loading, juts skip bad placed sections\n"
					       " -r: reset DSP and load SRkernel, exit\n"
					       " -e address: Exec DSP prog at address, exit\n"
					       " -m: run Sranger_Mk2 memory debugger, no load\n"
					       " -L #no:  Set Sranger_Mk2 LED (#no: off=0, red=1, green=2, orange=3)\n"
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
		int retrys = 3;
		if(OpenDevice()){ /* failed ? */
			printf("Error opening Sranger_Mk2 device.\n");
			goto cleanup_and_exit;
		}

		if (simulate){
			printf("Simulate: Kernel load, reset not performed.\n");
		} else {
			printf("\nMK2: no kernel load, no reset now.\n");
#if 0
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
#endif
		}
	}

	if (load_coff (usr_prog_name) < 0)
		goto cleanup_and_exit;

	printf ("Loading done.\n");
	printf( "Statistics ***  Total Bytes written: %06x Words: %06x\n", cl_nbytes, cl_nbytes>>1);
	printf ("loweset written Byte address: %06x  highest %06x\n", cl_lower, cl_upper);
	printf (">============== Word address: %06x  ======= %06x\n", cl_lower>>1, cl_upper>>1);

	printf ("C Entrypoint _c_int00: 0x%06x\n", Address_c_int00);

	/* run program now? */
	if (!no_exec){
		gint32 result=0;
		if (simulate) {
			printf("Simulate: Kernel Exec at address 0x%06x -- skipped --\n", Address_c_int00);
		} else {
			printf("Kernel Exec at address 0x%06x\n", Address_c_int00);
			if ((result = ioctl (dsp, SRANGER_MK2_IOCTL_KERNEL_EXEC, (unsigned long)Address_c_int00)) < 0){
				fprintf (stderr, "ioctl error (%s): KERNEL_EXEC failed\n", strerror(result));
				goto cleanup_and_exit;
			}
			else
				printf ("Branch initiated.\n");
		}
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

	if (dsp){
		close (dsp);
		if(verbose) printf("By.\nConnection to DSP closed.\n");
	} else if(verbose) printf("By.\nNo connection to DSP to be closed.\n");
	return 0;
}

/*-----------------------------------------------------------------------*/
/* OPEN THE COFF FILE.  IF THE HOST DISTIGUISHES FILE TYPES, BE SURE     */
/* TO OPEN IT AS A BINARY FILE.                                          */
/*-----------------------------------------------------------------------*/

int load_coff(gchar *prog_file_name){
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
			printf("\nULONG Dump OK.\n");
		return 1;
	}
	
	/* if not already open, connect to dsp device */
	if(!dsp)
		if(OpenDevice()){ /* failed ? */
			printf("Error opening Sranger_Mk2 device, exiting.\n");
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
// int            nbytes;                   /* NUMBER OF 8-BIT BYTES        */
// T_ADDR         addr;                     /* TARGET DESTINATION ADDRESS   */
// int            page;                     /* TARGET DESTINATION PAGE      */
/****************************************************************************/
int 
mem_write (unsigned char *buffer0, int nbytes, T_ADDR addr, int page)
{
	int i;
	unsigned char *buffer;
	buffer = g_new (unsigned char, nbytes+2);
	memset (buffer, 0, nbytes+2);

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
		printf("\n* Page %02d  Address [%06x] Length %d: *\n",
		       page, address, nbytes);

		if (verbose > 2)
			dumpbuffer_a0 (buffer, nbytes, 0, address>>1, 'B');
	}

/* Dump only and exit */
	if(uldump){
#if 0
		unsigned long value, temp;
		static unsigned long lastaddr=0;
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

	if(dsp)
		ioctl(dsp, SRANGER_MK2_IOCTL_W_LEDS, 1); // LED red


	/* check if we do a special kernel load */
	if (kernel_load > 0){
		int i, nerr;
		unsigned char *verify_buffer;
		struct { 
			unsigned short index;
			unsigned short length;
			void *buffer;
		} args;
						
		/* using HPI Move to load kernel */
		if (verbose) printf ("HPI Move in kernel transfer mode,\n"
				     " forced target address: 0x%04x\n"
				     " actual length....... : 0x%04x\n",
				     kernel_load, nbytes);

                if (simulate){
                        if (verbose) printf ("Kernel Load no performed, simulate load only - STOPPING here\n");
                        goto out;
                }

		printf ("Kernel Load not performed for MK2 by now - skipping\n");
		goto out;

		args.index  = kernel_load; /* address */
		args.length = kernel_length = nbytes; /* actual length in bytes */
		args.buffer = buffer; /* buffer */
		nerr = ioctl (dsp, SRANGER_MK2_IOCTL_HPI_MOVE_OUTREQUEST, &args);
		if (verbose) printf ("ioctl HPI_MOVE_OUT: %x\n", nerr);
		if (nerr < 0)
			goto outerr;

		// verify only if address >= 0x0080
		if (kernel_load >= 0x0080){
			verify_buffer = g_new (unsigned char, nbytes);
			args.buffer = verify_buffer;
			memset (verify_buffer, 0xea, sizeof (verify_buffer));
			nerr = ioctl (dsp, SRANGER_MK2_IOCTL_HPI_MOVE_INREQUEST, &args);
			if (verbose) printf ("ioctl HPI_MOVE_IN: %x\n", nerr);
								
			for (nerr=i=0; i<nbytes; ++i)
				if (buffer[i] != verify_buffer[i]) 
					++nerr;

			if (nerr > 0){
				printf ("Verify: %d Errors -- stopping load.\n", nerr);
			}		
			g_free (verify_buffer);
			if (nerr > 0)
				goto outerr;
		}
	}else{
                gint32 nerr,i;
                unsigned char *verify_buffer;
                T_ADDR test = addr;
                int error_restricted = 0;
                if (verbose) printf ("Testing for restricted areas, alignment, holes.\nSegement Byte Address Range is 0x%06x .. 0x%06x [0x%04x]\n", 
                                     addr, addr+nbytes, nbytes);

		if (test&1) { printf ("Error: Section starts at odd address 0x%06x.\n", test); error_restricted=3; }
		
                if (test == 0x100) { printf ("Info: Vector table destination detected. (OK) Loading Trap #%d .. #%d\n", 0, (nbytes>>3) -1); 
			if (verbose > 1)
				dumpvectors(buffer, nbytes, addr>>1);
		}

                if (test < 0x100) { printf ("EE Restricted area 1 (DSPregs) detected.\n"); error_restricted = 1; }
                if (test >= 0x200 && test < 0x800) { printf ("EE Restricted area 2 (MBox, Kernel) detected.\n"); error_restricted = 2; }
                test += nbytes;
                if (test < 0x100) { printf ("EE Restricted area 1 (DSPregs) detected.\n"); error_restricted = 1; }
                if (test >= 0x200 && test < 0x800) { printf ("EE Restricted area 2 (MBox, Kernel) detected.\n"); error_restricted = 2; }


                if ( error_restricted > 0 ) {
                        printf ("Preventing  %04x words load to .. %06x ---------------[p%d]\n", nbytes>>1, addr, page);
                        if (verbose) printf ("Load would alter restricted area [%d] - skipping this section.\n", error_restricted);
                        if ( !f_proceed ) {
                                printf ("force_proceed (-f) not specified, stopping load now.\n");
                                goto outerr;
                        }
                } else {

                        if (verbose) printf ("Loading into DATA_SPACE at %06x\n", addr);
                                        
                        if (nbytes > 0x8000){
                                printf ("Error, section to large: %04x words at %06x\n", nbytes>>1, addr);
                        } else {
                                printf ("Downloading %04x words to ....... %06x Word Address -- page %d\n", nbytes>>1, addr>>1, page);
                                printf (">========== %04x bytes to ....... %06x Byte Address -- page %d\n", nbytes, addr, page);

				// keep track of max range
				if (cl_lower == cl_upper){
					cl_lower = addr;
					cl_upper = addr+nbytes-1;
					cl_nbytes = nbytes;
				} else {
					if (addr < cl_lower) cl_lower = addr;
					if (addr+nbytes-1 > cl_upper) cl_upper = addr+nbytes-1;
					cl_nbytes += nbytes;
				}
				

                                if (addr == 0x0100 && no_vectors){
                                        printf ("No Vectors load option set: skipping section.\n");
                                        goto out;
                                }

				if (nbytes&1){
					printf ("Warning: 1 Byte hole detect at .. %06x Byte Address. Filling.\n", addr+nbytes-1);
					nbytes++;
				}

                                if (simulate){
                                        if ( verbose ) printf ("Simulate Load - STOPPING here\n");
                                        goto out;
                                }

				lseek (dsp, addr>>1, SRANGER_MK2_SEEK_DATA_SPACE);

                                write (dsp, buffer, nbytes);
                                verify_buffer = g_new (unsigned char, nbytes);
                                memset (verify_buffer, 0xea, sizeof (verify_buffer));
                                read (dsp, verify_buffer, nbytes);
                                for (nerr=i=0; i<nbytes; ++i)
                                        if (buffer[i] != verify_buffer[i]){
						if (++nerr < 10 || verbose > 1) 
							printf ("EE: Verify Error at Byte %06x, read: %02x expected: %02x\n", 
								i+addr, verify_buffer[i], buffer[i]);
					}
                                g_free (verify_buffer);
				if (nerr >= 10) printf ("EE: more ... (use -v -v to see all)\n");

                                if (nerr > 0) {
					printf ("Verify: %d Errors -- stopping load.\n", nerr);
                                        goto outerr;
				}
                        }
                }
	}

out:
        g_free (buffer);

	if (dsp)
		ioctl (dsp, SRANGER_MK2_IOCTL_W_LEDS, 2); // LED green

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

int loader()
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
int set_reloc_amount()
{
	int i;
		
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
short indx;
{
//       if(verbose) printf("LOOKUP:: sym %16s:  0x%08lx\n", sym->_n._n_name, sym->n_value);
}


/****************************************************************************/
/*                                                                          */
/* LOAD_SYMS() - Stub for symbol load routine.  This routine is only called */
/*               if the global flag 'need_symbols' is TRUE.                 */
/*                                                                          */
/****************************************************************************/
int load_syms(need_reloc)
int need_reloc;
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
int size;
{
	char *p = (char*)malloc(size);
	if (p) return p;

	printf("\n>> out of memory\n");
	exit(1);
}

void *mralloc(p, size)
char *p;
int size;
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
long  b,c,d,e,f,g;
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
	int col, row;			/* used to retain current position */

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
	int key;

	int i;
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
	lseek (dsp, FB_SPM_MAGIC_ADR, SRANGER_MK2_SEEK_DATA_SPACE);
	read (dsp, magic, sizeof (magic)); 
  
	swap_flg = 0;
	if (magic[0] != FB_SPM_MAGIC){
		swapshort (&magic[0]);
		if (magic[0] != FB_SPM_MAGIC){
			printf ("Wrong Magic\n");
			return;
		}
		// no swapp all to fix endianess
		swap_flg = 1;
		for (i=1; i<64; ++i){
			if (magic[i])
				swapshort (&magic[i]);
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
				short value[256];
				int j;
				move (3+i, 1);
				lseek (dsp, watch[i].magic_id ? 
				       magic[watch[i].magic_id]+watch[i].address : watch[i].address,
				       SRANGER_MK2_SEEK_DATA_SPACE);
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
						long *val = (long*)(&value[j]);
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
	int  i=0;
	char string[1024];

	switch(kee()){
	case 0 : /* fclose(int handle) */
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
	case 3 : /* fread(int offset, int size, int handle) */
	{
//   int a,b,c,ret;
//   a=kee(); b=kee(); c=kee();
//    ret=read(c,string,b);
//    for(i=0; i<b; i++) store(0x1f400+i+a,string[i]);
//    emit(ret);
	}
	break;
	case 4 : /* fwrite(int offset, int size, int handle) */
	{
//   int a,b,c,ret;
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
int control(int code)
{
	int x, y;		/* Used to retain cursor position */
	int cursor;		/* Cursor on/off status */
	int key;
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



