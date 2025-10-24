; /* SRanger DSP Asm code
;  *
;  * A Dolby (Digital) Pro-Logic (Thx) emulation and demonstration
;  * for the Signal Ranger SP2 DSP board
;  * Additional Sound Field processing options and more...
;  *
;  * Copyright (C) 2003 Percy Zahl
;  *
;  * Authors: Percy Zahl <zahl@users.sf.net>
;  * WWW Home:
;  * DSP part:  http://sranger.sf.net
;  *
;  * This program is free software; you can redistribute it and/or modify
;  * it under the terms of the GNU General Public License as published by
;  * the Free Software Foundation; either version 2 of the License, or
;  * (at your option) any later version.
;  *
;  * This program is distributed in the hope that it will be useful,
;  * but WITHOUT ANY WARRANTY; without even the implied warranty of
;  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;  * GNU General Public License for more details.
;  *
;  * You should have received a copy of the GNU General Public License
;  * along with this program; if not, write to the Free Software
;  * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.
;  */

;____________________________________________________________________________
;
; Notes:		 Decimating Bass FIR not yet perfect...
;____________________________________________________________________________

        .width   80
        .length  55
        .title "ASM functions"
        .mmregs

;____________________________________________________________________________
;
;       Extern variables
;____________________________________________________________________________

		.global _bass					; input "center" and output
		.global _dec_i				    ; decimating index of buffer to use (this is the trick)


;____________________________________________________________________________
;
;       Some defintions
;____________________________________________________________________________

firlen		.set	128			; FIR length

firavg		.set	32			; FIR avg length

;____________________________________________________________________________
;
;       Buffer and filter
;____________________________________________________________________________


                 	.global _surround_delayline
_surround_delayline .usect "buffer_mem_align_11", 2048

                	.global _left_delayline
_left_delayline	    .usect "buffer_mem_align_11", 2048

		           	.global _right_delayline
_right_delayline    .usect "buffer_mem_align_11", 2048

                	.global _gain_buffer
_gain_buffer 	    .usect "buffer_mem_align_11", 2048
		
					.global _sub_buffer
_sub_buffer 	    .usect "buffer_mem_align_11", 2048

					.global _sub2_buffer
_sub2_buffer 	    .usect "subbuffer2_mem", 32

					.global _bass_filter			; Subwoofer FIR parameter
_bass_filter 	    .sect "bass_filter"             ; 128 parameters
		.word -7
		.word 132
		.word -68
		.word -59
		.word -36
		.word -8
		.word 22
		.word 44
		.word 48
		.word 29
		.word -7
		.word -45
		.word -65
		.word -55
		.word -14
		.word 38
		.word 79
		.word 85
		.word 48
		.word -19
		.word -85
		.word -117
		.word -92
		.word -17
		.word 75
		.word 142
		.word 145
		.word 74
		.word -42
		.word -152
		.word -198
		.word -150
		.word -19
		.word 136
		.word 243
		.word 240
		.word 115
		.word -82
		.word -263
		.word -335
		.word -246
		.word -21
		.word 244
		.word 421
		.word 410
		.word 189
		.word -160
		.word -481
		.word -607
		.word -443
		.word -22
		.word 488
		.word 845
		.word 835
		.word 383
		.word -387
		.word -1167
		.word -1558
		.word -1222
		.word -22
		.word 1889
		.word 4094
		.word 6027
		.word 7155
		.word 7155
		.word 6027
		.word 4094
		.word 1889
		.word -22
		.word -1222
		.word -1558
		.word -1167
		.word -387
		.word 383
		.word 835
		.word 845
		.word 488
		.word -22
		.word -443
		.word -607
		.word -481
		.word -160
		.word 189
		.word 410
		.word 421
		.word 244
		.word -21
		.word -246
		.word -335
		.word -263
		.word -82
		.word 115
		.word 240
		.word 243
		.word 136
		.word -19
		.word -150
		.word -198
		.word -152
		.word -42
		.word 74
		.word 145
		.word 142
		.word 75
		.word -17
		.word -92
		.word -117
		.word -85
		.word -19
		.word 48
		.word 85
		.word 79
		.word 38
		.word -14
		.word -55
		.word -65
		.word -45
		.word -7
		.word 29
		.word 48
		.word 44
		.word 22
		.word -8
		.word -36
		.word -59
		.word -68
		.word 132
		.word -7

					.global _bass2_filter			; Subwoofer FIR parameter
_bass2_filter 	    .sect "bass2_filter"             ; 32 parameters
        .word 2000
        .word 1996
        .word 1984
        .word 1964
        .word 1937
        .word 1902
        .word 1861
        .word 1813
        .word 1760
        .word 1701
        .word 1637
        .word 1570
        .word 1500
        .word 1426
        .word 1351
        .word 1275
        .word 1199
        .word 1122
        .word 1046
        .word 972
        .word 899
        .word 828
        .word 760
        .word 694
        .word 632
        .word 573
        .word 517
        .word 465
        .word 417
        .word 372
        .word 331
        .word 293

; sum = 41629
;for (s=0,i=0; i<32; ++i){ printf("        .word %d\n", e=round(4000*exp(-0.008*i*i))); s+=e; } s;

;____________________________________________________________________________
;
;      asm (decimating -- via trick) fir function
;____________________________________________________________________________

		.global	_asm_decfir

_asm_decfir:

		; Save Context
	
		PSHM	ST0
		PSHM	ST1
		PSHM	T
		PSHM	AR0
		PSHM	AG
		PSHM	AH
		PSHM	AL
	
		; Set DSP mode
	
		SSBX	FRCT
		RSBX	OVM
	
		; Init sub_buffer with new sample *********

;		ANDM    #0x0007, *(_dec_i)
  		MPY     *(_dec_i), #firlen, A
  		ADD     #_sub_buffer, A
 		STLM    A, AR0				;  AR0 = start of decimating buffer used
 		STLM    A, AR0				;  AR0 = start of decimating buffer used -- that´s weiered!?!
;;  		STM     #_sub_buffer+firlen, AR0
 		MVKD  	*(_bass), *AR0 		;  put new value into buffer
							
		; Filter 1

 		ADD     #firlen-1, A
		STLM    A, AR0				;  AR0 = end of decimating buffer used
		STLM    A, AR0				;  AR0 = end of decimating buffer used
;;  		STM     #_sub_buffer+firlen+firlen-1, AR0
	
		RPTZ    A,#firlen-1    
		MACD    *AR0-,_bass_filter,A

		; Saturation of A register

		SAT     A

		; Smooth out FIR
		; Init buffer2 with new sample *********
	
		STH		A, *(_sub2_buffer)
	
		; Filter 2

    	STM     #_sub2_buffer+firavg-1, AR0   	; AR0 = end of buffer
    	RPTZ    A, #firavg-1           
    	MACD    *AR0-, _bass2_filter, A

		; Saturation of A register

		SAT     A
	
		; Save filter output
	
		STH		A, *(_bass)
		ANDM	#0xFFFE, *(_bass)

		; Restore context
	
		POPM	AL
		POPM	AH
		POPM	AG
		POPM	AR0
		POPM	T
		POPM	ST1
		POPM	ST0

		RET


.end                
