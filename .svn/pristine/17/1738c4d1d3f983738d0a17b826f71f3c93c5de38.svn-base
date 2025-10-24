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


#include "main_statemaschine.h"
#include "rtengine.h"
#include "ReadWrite_GPIO.h"
#include "task_names.h"

#ifdef WATCH_ENABLE
extern WATCH            watch;
#endif

extern SPM_STATEMACHINE state;
extern ANALOG_VALUES    analog;
extern WAVEGEN          wavegen;
extern CR_OUT_PULSE     CR_out_pulse;
extern CR_GENERIC_IO    CR_generic_io;
extern A810_CONFIG      a810_config;
extern DATA_SYNC_IO     data_sync_io;
extern SIGNAL_MONITOR   sig_mon;

extern	void asm_calc_mix_log ();


//#define MANUALCONTROL
#ifdef MANUALCONTROL
#define STOP_RT_TASK(N)         if(!state.id_task_control[3].process_flag&0x40) state.dp_task_control[N].process_flag  = 0x00
#define START_RT_TASK(N)        if(!state.id_task_control[3].process_flag&0x40) state.dp_task_control[N].process_flag |= 0x10
#define START_RT_TASK_ALWAYS(N) if(!state.id_task_control[3].process_flag&0x40) state.dp_task_control[N].process_flag |= 0x10
#define START_RT_TASK_EVEN(N)   if(!state.id_task_control[3].process_flag&0x40) state.dp_task_control[N].process_flag |= 0x20
#define START_RT_TASK_ODD(N)    if(!state.id_task_control[3].process_flag&0x40) state.dp_task_control[N].process_flag |= 0x40
#else
#define STOP_RT_TASK(N)         state.dp_task_control[N].process_flag  = 0x00
#define START_RT_TASK(N)        state.dp_task_control[N].process_flag |= 0x10
#define START_RT_TASK_ALWAYS(N) state.dp_task_control[N].process_flag |= 0x10
#define START_RT_TASK_EVEN(N)   state.dp_task_control[N].process_flag |= 0x20
#define START_RT_TASK_ODD(N)    state.dp_task_control[N].process_flag |= 0x40
#endif


#pragma CODE_SECTION(idle_task_001, ".text:slow")
int idle_task_001(void){
  return 0;
}

#pragma CODE_SECTION(idle_task_002, ".text:slow")
int idle_task_002(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_003, ".text:slow")
int idle_task_003(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_004, ".text:slow")
int idle_task_004(void){
	// simply map data in and out
        int i;
	for (i=0; i<8; ++i){
                AIC_OUT(i)   = _sshl (analog.out_value[i], -16);
                analog.in_value[i] = AIC_IN(i);
	}
        return 0;
}

#pragma CODE_SECTION(process_mode_set, ".text:slow")
void process_mode_set (int m){
}

#pragma CODE_SECTION(process_mode_clr, ".text:slow")
void process_mode_clr (int m){
}

#pragma CODE_SECTION(idle_task_005, ".text:slow")
int idle_task_005(void){
        /* state change request? */
        if (state.set_mode){
                state.mode |= state.set_mode;
                process_mode_set (state.set_mode);
                state.set_mode = 0;
                return 1;
        }
        if (state.clr_mode){
                state.mode &= ~state.clr_mode;
                process_mode_clr (state.clr_mode);
                state.clr_mode = 0;
                return 1;
        }
        return 0;
}

#pragma CODE_SECTION(idle_task_006, ".text:slow")
int idle_task_006(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_007, ".text:slow")
int idle_task_007(void){
#if 0
        /* module signal configuration management */
        if (sig_mon.mindex >= 0){
                if (sig_mon.signal_id < 0)
                        query_signal_input ();  // read back a input signal configuration
                else
                        adjust_signal_input ();  // adjust a input signal configuration
                return 1;
        }		
#endif
        return 0;
}

#pragma CODE_SECTION(idle_task_008, ".text:slow")
int idle_task_008(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_009, ".text:slow")
int idle_task_009(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_010, ".text:slow")
int idle_task_010(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_011, ".text:slow")
int idle_task_011(void){
        /* Start Autoapproach/run Mover ? */
        if (wavegen.start){
                init_wavegen ();
                START_RT_TASK (RT_TASK_WAVEPLAY);
                return 1;
        }
        if (wavegen.stop){
                STOP_RT_TASK (RT_TASK_WAVEPLAY);
                stop_wavegen ();
                return 1;
        }
        return 0;
}

#pragma CODE_SECTION(idle_task_012, ".text:slow")
int idle_task_012(void){
        /* Start CoolRunner IO pulse ? */
        if (CR_out_pulse.start){
	        //init_CR_out_pulse ();
                START_RT_TASK (RT_TASK_GPIO);
                return 1;
        }
        if (CR_out_pulse.stop){
                STOP_RT_TASK (RT_TASK_GPIO);
                //stop_CR_out_pulse ();
                return 1;
        }
        return 0;
}

#pragma CODE_SECTION(idle_task_013, ".text:slow")
int idle_task_013(void){
        /* Control GPIO pins ? */
        if (CR_generic_io.start){
                switch (CR_generic_io.start){
                case 1: WR_GPIO (GPIO_Data_0, &CR_generic_io.gpio_data_out, 1); break; // write port (0..15 back of the box)
                case 2: WR_GPIO (GPIO_Data_0, &CR_generic_io.gpio_data_in, 0); break; // read port (0..15 back of the box)
                case 3: WR_GPIO (GPIO_Dir_0, &CR_generic_io.gpio_direction_bits, 1); break; // reconfigure port back of the box	
#ifdef ENABLE_SCAN_GP53_CLOCK
                case 10: GPIO_CLR_DATA23 = (CR_generic_io.gpio_direction_bits&0x00E0)<<16; break; // CLR DSP GP pins 53/54/55
                case 11: GPIO_SET_DATA23 = (CR_generic_io.gpio_direction_bits&0x00E0)<<16; break; // SET DSP GP pins 53/54/55
                case 20: CLR_DSP_GP53; break;
                case 21: SET_DSP_GP53; break;
                case 22: CLR_DSP_GP54; break;
                case 23: SET_DSP_GP54; break;
                case 24: CLR_DSP_GP55; break;
                case 25: SET_DSP_GP55; break;
                case 30: configure_DSP_GP_PINS(); break; // configure for DSP GPIO pins 53,54,55 usage
			//case 99: *(volatile unsigned short*)(GPIO_Data_0) = CR_generic_io.gpio_data_out; break;
#endif
                default: break;
                }
                CR_generic_io.start=0;
                return 1;
        }
        return 0;
}

#pragma CODE_SECTION(idle_task_014, ".text:slow")
int idle_task_014(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_015, ".text:slow")
int idle_task_015(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_016, ".text:slow")
int idle_task_016(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_017, ".text:slow")
int idle_task_017(void){
        int i;
// ============================================================
// PROCESS MODULE: SIGNAL MONITOR data copy processing
// ============================================================
        for (i=0; i<NUM_MONITOR_SIGNALS; ++i)
                sig_mon.signal[i] = *sig_mon.signal_p[i];

        return 0;
}

#pragma CODE_SECTION(idle_task_018, ".text:slow")
int idle_task_018(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_019, ".text:slow")
int idle_task_019(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_020, ".text:slow")
int idle_task_020(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_021, ".text:slow")
int idle_task_021(void){
// ============================================================
// PROCESS MODULE: smart RT task supervisor
// ============================================================
        return 0;
}

#pragma CODE_SECTION(idle_task_022, ".text:slow")
int idle_task_022(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_023, ".text:slow")
int idle_task_023(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_024, ".text:slow")
int idle_task_024(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_025, ".text:slow")
int idle_task_025(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_026, ".text:slow")
int idle_task_026(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_027, ".text:slow")
int idle_task_027(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_028, ".text:slow")
int idle_task_028(void){
        return 0;
}

#pragma CODE_SECTION(idle_task_029, ".text:slow")
int idle_task_029(void){
        return 0;
}


#pragma CODE_SECTION(idle_task_030, ".text:slow")
int idle_task_030(void){
        return 1;
}

/* Auxillary Random Number Generator */

#define RNG_a 16807         /* multiplier */
#define RNG_m 2147483647L   /* 2**31 - 1 */
#define RNG_q 127773L       /* m div a */
#define RNG_r 2836          /* m mod a */

DSP_INT32 randomnum = 1L;

#pragma CODE_SECTION(idle_task_031, ".text:slow")
int idle_task_031(void){
        DSP_INT32 lo, hi;
        // ============================================================
        // PROCESS MODULE: NOISE GENERATOR (RANDOM NUMBER)
        // ============================================================

        lo = _lsmpy (RNG_a, randomnum & 0xFFFF);
        hi = _lsmpy (RNG_a, (DSP_UINT32)randomnum >> 16);
        lo += (hi & 0x7FFF) << 16;
        if (lo > RNG_m){
                lo &= RNG_m;
                ++lo;
        }
        lo += hi >> 15;
        if (lo > RNG_m){
                lo &= RNG_m;
                ++lo;
        }
        randomnum = lo;
	analog.noise = randomnum;

        return 1;
}

#pragma CODE_SECTION(idle_task_032, ".text:slow")
int idle_task_032(void){
        // 1s Timer
        state.DSP_count_seconds++;
        if (state.DSP_seconds > 0)
                state.DSP_seconds--;
        else{
                state.DSP_seconds = 59;
                state.DSP_minutes++;
        }
        return 1;
}


typedef int (*func_ptr)(void);

func_ptr idle_task_list[NUM_IDLE_TASKS] = {
        idle_task_001, idle_task_002, idle_task_003, idle_task_004,
        idle_task_005, idle_task_006, idle_task_007, idle_task_008,
        idle_task_009, idle_task_010, idle_task_011, idle_task_012,
        idle_task_013, idle_task_014, idle_task_015, idle_task_016,
        idle_task_017, idle_task_018, idle_task_019, idle_task_020,
        idle_task_021, idle_task_022, idle_task_023, idle_task_024,
        idle_task_025, idle_task_026, idle_task_027, idle_task_028,
        idle_task_029, idle_task_030, idle_task_031, idle_task_032
};



int run_next_priority_job(void){
        static int iip=0;
        int i;
        for (i=iip; i<NUM_IDLE_TASKS; i++){
                if (state.id_task_control[i].process_flag & 0x10){
                        state.id_task_control[i].process_flag |= 1;
                        if (idle_task_list [i] ()){
                                state.id_task_control[i].timer_next = state.DSP_time; // since last data process end
                                state.id_task_control[i].exec_count++; // was actually processing, count n calls in flag of idle tasks
                                iip = (i+1) & (NUM_IDLE_TASKS-1);
                                return 1;
                        }
                        state.id_task_control[i].process_flag &= 0xf0;
                }
        }
        iip=0;
        return 0;
}

// NOTE: CHECK FOR state.DSP_time looping conditon "rep timer" mode
int run_next_sync_job(void){
        static int iip=0;
        int i;
        long long delta;
        for (i=iip; i<NUM_IDLE_TASKS; i++){
                if (state.id_task_control[i].process_flag & 0x20){
                        delta = (long long)state.id_task_control[i].timer_next - (long long)state.DSP_time;
                        if (delta < 0 || delta > 0x7FFFFFFFLL){
                                state.id_task_control[i].process_flag |= 1;
                                state.id_task_control[i].timer_next = state.DSP_time + state.id_task_control[i].interval; // next time due, too close to now
                                if (idle_task_list [i] ()){
                                        state.id_task_control[i].exec_count++; // was actually processing, count n calls in flag of idle tasks
                                        iip = (i+1) & (NUM_IDLE_TASKS-1);
                                        return 1;
                                }
                                state.id_task_control[i].process_flag &= 0xf0;
                        }
                }
        }
        iip=0;
        return 0;
}

// NOTE: CHECK FOR state.DSP_time looping conditon "clock" mode
#pragma CODE_SECTION(run_next_sync_job_precision, ".text:slow")
int run_next_sync_job_precision(void){
        static int iip=0;
        int i;
        long long delta;
        for (i=iip; i<NUM_IDLE_TASKS; i++){
                if (state.id_task_control[i].process_flag & 0x40){
                        delta = (long long)state.id_task_control[i].timer_next - (long long)state.DSP_time;
                        if (delta < 0 || delta > 0x7FFFFFFFLL){
                                state.id_task_control[i].process_flag |= 1;
                                if ( -delta < state.id_task_control[i].interval && !(delta > 0))
                                        state.id_task_control[i].timer_next += state.id_task_control[i].interval; // next time due -- exact
                                else
                                        state.id_task_control[i].timer_next = state.DSP_time + state.id_task_control[i].interval; // next time due, too close to now
                                if (idle_task_list [i] ()){
                                        state.id_task_control[i].exec_count++; // was actually processing, count n calls in flag of idle tasks
                                        iip = (i+1) & (NUM_IDLE_TASKS-1);
                                        return 1;
                                }
                                state.id_task_control[i].process_flag &= 0xf0;
                        }
                }
        }
        iip=0;
        return 0;
}


void dsp_idle_loop (void){
	/* configure GPIO all in for startup safety -- this is ans should be default power-up, just to make sure again */
	int i = 0x0000; WR_GPIO (GPIO_Dir_0, &i, 1);

	for(;;){	/* forever !!! */

                /* LOW PRIORITY: Process Priority Idle Tasks */
                if (run_next_priority_job())
                        continue;
                
                /* LOW PRIORITY: Process Timed Idle Tasks */
                if (run_next_sync_job())
                        continue;
                
                /* LOW PRIORITY: Precision Process Timed Idle Tasks -- intervall >> 100 please */
                if (run_next_sync_job_precision())
                        continue;
                
	} /* repeat idle loop forever... */
}

/* END */
