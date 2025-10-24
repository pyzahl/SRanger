/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

/* SRanger and Gxsm - Gnome X Scanning Microscopy Project
 * universal STM/AFM/SARLS/SPALEED/... controlling and
 * data analysis software
 *
 * DSP tools for Linux
 *
 * Copyright (C) 1999,2000,2001,2002 Percy Zahl
 *
 * Authors: Percy Zahl <zahl@users.sf.net>
 * WWW Home:
 * DSP part:  http://sranger.sf.net
 * Gxsm part: http://gxsm.sf.net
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

// #include "g_intrinsics.h"
#include "main_dataexchange.h"
#include "rtengine.h"

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern WAVEGEN          wavegen;
extern CR_OUT_PULSE     CR_out_pulse;

extern RECORDER recorder;

int app_ci_signum=1;
int tmp_i=0;
DSP_UINT32 tmp_s=0;
DSP_INT16 *waveptr;

// initialize for mover and wavegenroach
#pragma CODE_SECTION(init_wavegen, ".text:slow")
void init_wavegen (){
	// now prepare for starting...
	wavegen.start = 0;
	wavegen.stop  = 0;

	// init mover
	wavegen.sample_count = 0; 
	wavegen.cycle_count = 0; 
	waveptr = &recorder.ring_buffer[1][0]; // shared use

	// set start state for wavegen
	tmp_s = 0;

	// enable job
	wavegen.pflg = 1;
}

// stop all mover/approach actions, cleanup
#pragma CODE_SECTION(stop_wavegen, ".text:slow")
void stop_wavegen (){
        int tmp_i;
        
	wavegen.start = 0;
	wavegen.stop  = 0;

        for (tmp_i=0; tmp_i<wavegen.n_wave_channels; ++tmp_i)
                analog.wave[wavegen.channel_mapping[tmp_i] & 7] = 0;

	// switch off after next analog (iobuf) update
	wavegen.pflg  = 0;
}

// Dummy Macro, no IO yet!
#define IOBIT_SET(N)
#define IOBIT_CLR(N)



// generate mover ramp signal (parabel sections)
//#pragma CODE_SECTION(run_wavegen, ".text:slow")

// generate mover/coarse motion signals from wave forms -- analog.out[] are used to define mapping
// ==> final signal distribution to OUT-channels as requested later in data process.
// ==> overrides XYZ-0 and -Scan signals if engaged as configured!
void run_wavegen (){
        // play multi channel wave form?
        if (!wavegen.pflg)
                return; // make sure not stop task in progress
        
        ++tmp_s;
	if (tmp_s == 1){ // set waves to next values
                for (tmp_i=0; tmp_i<wavegen.n_wave_channels; ++tmp_i, wavegen.sample_count++)
                        analog.wave[wavegen.channel_mapping[tmp_i] & 7] = waveptr[wavegen.sample_count];
	} else { // hold waves, check hold complete
                if (tmp_s >= wavegen.wave_speed)
                        tmp_s = 0; // start over next
                else // hold, do nothing
                        return;
	}
	
	if (wavegen.sample_count >= wavegen.wave_length){ // check if wave len exeeded, done.
                wavegen.sample_count = 0; // wave cycle completed
                ++wavegen.cycle_count;
		wavegen.count_axis[wavegen.axis] += wavegen.dir;

		// all steps done?
                if(wavegen.cycle_count >= wavegen.max_wave_cycles && wavegen.max_wave_cycles){
                        wavegen.stop = 1; // stop self
                        wavegen.pflg = 0; // done, max number steps exceeded
			return;
                }
        }
}


