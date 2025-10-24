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

	talking with Signal Ranger

*/


#include <ctype.h>
#include <time.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <curses.h>
#include <sys/ioctl.h>

#include "../../config.h"
#include "header.h"

#include "sranger_ioctl.h"

#ifndef WORDS_BIGENDIAN
#define WORDS_BIGENDIAN 0
#endif

#define BYTE unsigned char

extern int dsp;                    /* Device used for talking */
extern int kernel_load;            /* SRkernel load mode             */
extern int kernel_length;          /* used to return SRkernel length */
extern int simulate;

int load_coff ();

void swapushort(guint16 *addr)
{
	guint16 temp1,temp2;

	temp1 = temp2 = *addr;
	*addr = ((temp2 & 0xFF) << 8) | ((temp1 >> 8) & 0xFF);
}

/* int sr_reset()
 *
 * Signal Ranger reset cycle 
 *
 */

int sr_reset()
{
		int ret=0;
		if (verbose) printf("SR reset... LED orange by HPI\n");
		if (simulate) return 0; // no action in dummy mode!

		if (ioctl (dsp, SRANGER_IOCTL_ASSERT_DSP_RESET, 0) < 0){
				printf("Error, ASSERT_DSP_RESET\n");
				ret = -1;
		}

		if (ioctl (dsp, SRANGER_IOCTL_RELEASE_DSP_RESET, 0) < 0){
				printf("Error, RELEASE_DSP_RESET\n");
				ret = -1;
		}
		usleep (5000); /* wait 5ms */

		if (verbose && ret==0) printf("OK.\n");
		return ret;
}

/* int sr_load_SRkernel()
 *
 * a) Load the Kernel via HPI memory move at address 0x1008, 
 * length will be returned in kernel_length
 * b) Load ReloCode
 * c) Start and test if kernel is up
 */

int sr_load_SRkernel()
{
		int ret=0;
		const gchar k_name[]="kernel.out";

		/* put Kernel itself first */
		kernel_load = 0x1008;            /* enter SRkernel load mode, this is the load address */
        kernel_length = 0;               /* used to return SRkernel length */

		if (load_coff (k_name) < 0){     /* this loads the kernel COFF part and sets "kernel_length" */
				printf ("Error while loading SRkernel COFF <%s>.\n", k_name);
				kernel_load = 0;
				kernel_length = 0;
				return -1;
		}else{
				/*
				 * Definition the relocalisation code for the kernel
				 * (Numbers are in LITTLE ENDIANESS!!) 
				 */
				unsigned short relo[8] = { 
						0x7710, 0x1008, 0xF070, 0x010D,
						0x7190, 0x0080, 0xF073, 0x0080 
				};
				unsigned short start_address = 0x1000;

				if (verbose) printf ("First stage of SRkernel loading OK, length=0x%04x\n", kernel_length);
        
				/* update length operand in relo[3] */
				relo[3] = (unsigned short)((kernel_length>>1)-1);

				/* do we need to correct endianess ? */
				if (WORDS_BIGENDIAN){
						int i;
						for (i=0; i<8; ++i)
								swapushort (&relo[i]);
				}

				/* now load Relocalisation code at address = 0x1000, length = 8 */
				kernel_load = start_address;
				ret = mem_write ((unsigned char *)relo, 16, 0, 0);			
				if (ret >= 0){
						if (verbose) printf ("Second stage of SRkernel loading OK, length=0x%04x\n", kernel_length);
				} else
						printf ("Second stage of SRkernel loading failed.\n");

				/* Write 1000h at 7Fh to move and to start the Kernel */
				kernel_load = 0x007f;
				if (WORDS_BIGENDIAN) 
						swapushort (&start_address);

				/* load ReloCode now via HPI mem move */
				ret = mem_write ((unsigned char *)&start_address, 2, 0, 0);			
				if (ret >= 0) {
						if (verbose) printf ("Start of SRkernel OK, length=0x%04x\n", kernel_length);
				} else
 						printf ("Start SRkernel failed.\n");

				/* reset to normal operation */
				kernel_load = 0;
				kernel_length = 0;

				usleep (50000); /* wait for kernel get ready */

				/* test if SRkernel communication is working */
				{
						unsigned char tmp[0x1000];
						lseek (dsp, 0x1500, SRANGER_SEEK_DATA_SPACE);
						if ((ret=read (dsp, &tmp, 0x1000)) == 0x1000){
								printf ("SRkernel is up and running - LED green\n");
								if (ioctl(dsp, SRANGER_IOCTL_W_LEDS, 2) < 0){
										printf ("Error: cannot set LED, HPI crashed?\n");
										ret = -1;
								}
						} else {
								printf ("Error talking to SRkernel [%d] - LED red\n", ret);
								if (ioctl(dsp, SRANGER_IOCTL_W_LEDS, 1) < 0){
										printf ("Error: cannot set LED, HPI crashed?\n");
										ret = -1;
								}
						}
				}
		}
		return ret;
}


/*
  acked  returns true if the PC31 has acknowledged
  the last PC service request.
*/
int acked()
{
	return(ioctl(dsp, SRANGER_IOCTL_MBOX_EMPTY, 0));
}

/*
  srqed  returns true if the PC31 has posted a
  service request to the PC
*/
int srqed()
{
	return(ioctl(dsp, SRANGER_IOCTL_MBOX_FULL, 0));
}

/*
  srq  posts a service request to the PC31
  Usage is  srq(1);  to post a request to PC31.
  Usage is  srq(2);  to simulate a PC31 request to PC
*/
void srq(int value)
{
//  outport(SRQ, value);
}

/*
  ack  acknowledges a PC31 service request.
  i.e.  says to PC31 that service has been completed
*/
void ack()
{
//  outport(ACK, 0);
}

/*
  emit  writes a 16-bit "character" to the PC31
  using handshake
*/
void emit(int letter)
{
	while (ioctl(dsp, SRANGER_IOCTL_MBOX_WRITE, (unsigned long)letter) < 0)
		;
}

/*
  kee  returns a 16-bit "character" from PC31
  using handshake
*/
int kee()
{
	unsigned long l;
	
	while ((l = ioctl(dsp, SRANGER_IOCTL_MBOX_READ, 0)) < 0)
		;
	return((int)(l&0x0000ffff));
}

