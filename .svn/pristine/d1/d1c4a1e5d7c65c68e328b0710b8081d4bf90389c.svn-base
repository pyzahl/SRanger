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


#ifndef __SRANGER_MK2_DSP_SIGNALS_H
#define __SRANGER_MK2_DSP_SIGNALS_H

/**
# * CAUTION: DO NOT CHANGE FORMAT CONVENTIONS -- MUST MATCH SED SCRIPT TO CONVERT INTO PYTHON
#**/


/**
# * Signal Input management ID's for safe DSP based signal pointer adjustment methods.
# * And special command ID's for FLASH store/restore/erase (no defaults, only fixed power up fallback):
#**/

#define DSP_SIGNAL_VECTOR_ELEMENT_INDEX_REQUEST_MSK   0xffff0000

#define DSP_SIGNAL_NULL_POINTER_REQUEST_ID      0xfe01

#define DSP_SIGNAL_TABLE_STORE_TO_FLASH_ID      0xf001
#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_ID  0xf002
#define DSP_SIGNAL_TABLE_ERASE_FLASH_ID         0xf0ee
#define DSP_SIGNAL_TABLE_SEEKRW_FLASH_ID        0xf0e0
#define DSP_SIGNAL_TABLE_READ_FLASH_ID          0xf0e1
#define DSP_SIGNAL_TABLE_WRITE_FLASH_ID         0xf0e2
#define DSP_SIGNAL_TABLE_TEST0_FLASH_ID         0xf0e7
#define DSP_SIGNAL_TABLE_TEST1_FLASH_ID         0xf0e8

/**
# * Signal Input ID's for safe DSP based signal pointer adjustment methods
#**/

#define DSP_SIGNAL_MONITOR_INPUT_BASE_ID   0x0000

#define DSP_SIGNAL_BASE_BLOCK_A_ID         0x1000
#define DSP_SIGNAL_Z_SERVO_INPUT_ID       (DSP_SIGNAL_BASE_BLOCK_A_ID+1)
#define DSP_SIGNAL_M_SERVO_INPUT_ID       (DSP_SIGNAL_Z_SERVO_INPUT_ID+1)
#define DSP_SIGNAL_MIXER0_INPUT_ID        (DSP_SIGNAL_M_SERVO_INPUT_ID+1)
#define DSP_SIGNAL_MIXER1_INPUT_ID        (DSP_SIGNAL_MIXER0_INPUT_ID+1)
#define DSP_SIGNAL_MIXER2_INPUT_ID        (DSP_SIGNAL_MIXER1_INPUT_ID+1)
#define DSP_SIGNAL_MIXER3_INPUT_ID        (DSP_SIGNAL_MIXER2_INPUT_ID+1)
#define DSP_SIGNAL_DIFF_IN0_ID            (DSP_SIGNAL_MIXER3_INPUT_ID+1)
#define DSP_SIGNAL_DIFF_IN1_ID            (DSP_SIGNAL_DIFF_IN0_ID+1)
#define DSP_SIGNAL_DIFF_IN2_ID            (DSP_SIGNAL_DIFF_IN1_ID+1)
#define DSP_SIGNAL_DIFF_IN3_ID            (DSP_SIGNAL_DIFF_IN2_ID+1)

#define DSP_SIGNAL_BASE_BLOCK_B_ID         0x2000
#define DSP_SIGNAL_LOCKIN_A_INPUT_ID      (DSP_SIGNAL_BASE_BLOCK_B_ID+1)
#define DSP_SIGNAL_LOCKIN_B_INPUT_ID      (DSP_SIGNAL_LOCKIN_A_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE0_INPUT_ID     (DSP_SIGNAL_LOCKIN_B_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE1_INPUT_ID     (DSP_SIGNAL_VECPROBE0_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE2_INPUT_ID     (DSP_SIGNAL_VECPROBE1_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE3_INPUT_ID     (DSP_SIGNAL_VECPROBE2_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE0_CONTROL_ID   (DSP_SIGNAL_VECPROBE3_INPUT_ID+1)
#define DSP_SIGNAL_VECPROBE1_CONTROL_ID   (DSP_SIGNAL_VECPROBE0_CONTROL_ID+1)
#define DSP_SIGNAL_VECPROBE2_CONTROL_ID   (DSP_SIGNAL_VECPROBE1_CONTROL_ID+1)
#define DSP_SIGNAL_VECPROBE3_CONTROL_ID   (DSP_SIGNAL_VECPROBE2_CONTROL_ID+1)

#define DSP_SIGNAL_BASE_BLOCK_C_ID             0x3000
#define DSP_SIGNAL_OUTMIX_CH0_INPUT_ID        (DSP_SIGNAL_BASE_BLOCK_C_ID+1)
#define DSP_SIGNAL_OUTMIX_CH0_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH0_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH0_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH0_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH0_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH0_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH0_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH0_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH1_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH0_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH1_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH1_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH1_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH1_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH1_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH1_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH1_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH1_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH2_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH1_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH2_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH2_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH2_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH2_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH2_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH2_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH2_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH2_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH3_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH2_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH3_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH3_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH3_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH3_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH3_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH3_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH3_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH3_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH4_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH3_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH4_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH4_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH4_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH4_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH4_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH4_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH4_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH4_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH5_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH4_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH5_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH5_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH5_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH5_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH5_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH5_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH5_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH5_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH6_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH5_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH6_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH6_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH6_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH6_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH6_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH6_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH6_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH6_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH7_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH6_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH7_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH7_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH7_SUB_B_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH7_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH7_SMAC_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH7_SUB_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH7_SMAC_B_INPUT_ID (DSP_SIGNAL_OUTMIX_CH7_SMAC_A_INPUT_ID+1)

#define DSP_SIGNAL_OUTMIX_CH8_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH7_SMAC_B_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH8_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH8_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH9_INPUT_ID        (DSP_SIGNAL_OUTMIX_CH8_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH9_ADD_A_INPUT_ID  (DSP_SIGNAL_OUTMIX_CH9_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH10_INPUT_ID       (DSP_SIGNAL_OUTMIX_CH9_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH10_ADD_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH10_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH11_INPUT_ID       (DSP_SIGNAL_OUTMIX_CH10_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH11_ADD_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH11_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH12_INPUT_ID       (DSP_SIGNAL_OUTMIX_CH11_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH12_ADD_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH12_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH13_INPUT_ID       (DSP_SIGNAL_OUTMIX_CH12_ADD_A_INPUT_ID+1)
#define DSP_SIGNAL_OUTMIX_CH13_ADD_A_INPUT_ID (DSP_SIGNAL_OUTMIX_CH13_INPUT_ID+1)

#define DSP_SIGNAL_BASE_BLOCK_D_ID             0x4000
#define DSP_SIGNAL_ANALOG_AVG_INPUT_ID        (DSP_SIGNAL_BASE_BLOCK_D_ID+1)
#define DSP_SIGNAL_SCOPE_SIGNAL1_INPUT_ID     (DSP_SIGNAL_ANALOG_AVG_INPUT_ID+1)
#define DSP_SIGNAL_SCOPE_SIGNAL2_INPUT_ID     (DSP_SIGNAL_SCOPE_SIGNAL1_INPUT_ID+1)

#define LAST_INPUT_ID                          DSP_SIGNAL_SCO2_AMPLITUDE_INPUT_ID

/**
#* ERROR/WARNING RETURN CODES
#**/

#define DSP_SIGNAL_ADJUST_NEGID_ERROR                -2
#define DSP_SIGNAL_ADJUST_INVALIDID_ERROR            -3
#define DSP_SIGNAL_ADJUST_INVALID_SIGNAL_ERROR       -5
#define DSP_SIGNAL_ADJUST_INVALID_SIGNAL_INPUT_ERROR -6

#define DSP_SIGNAL_TABLE_STORE_TO_FLASH_WRITE_ERROR                   -2
#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_READ_ERROR                -3
#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_FLASH_BLOCKID_ERROR       -10
#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_VERSION_MISMATCH_ERROR    -11

#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_SIGNAL_LIST_VERSION_MISMATCH   -12
#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_INPUT_LIST_VERSION_MISMATCH    -13

#define DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_FLASH_DATE_WARNING        -20


/**
#* Signal pointers and description table for RT signal handling, stored in ext. DRAM on DSP in stripped version
#**/

#define DSP32Qs15dot16TOV     (10.0/(32767.*(1<<16)))
#define DSP32Qs15dot16TO_Volt (10.0/(32767.*(1<<16)))
#define DSP32Qs15dot0TO_Volt  (10.0/32767.)
#define DSP32Qs23dot8TO_Volt  (10.0/(32767.*(1<<8)))
#define CPN(N) ((double)(1LL<<(N))-1.)

#define NUM_SIGNALS 110

#define FB_SPM_FLASHBLOCK_IDENTIFICATION_A  0x10aa
#define FB_SPM_FLASHBLOCK_IDENTIFICATION_B  0x0001
#define FB_SPM_SIGNAL_LIST_VERSION          0x0007
#define FB_SPM_SIGNAL_INPUT_VERSION         0x0005

#define MAX_INPUT_NUMBER_LIMIT              0x100  // just a safey limit for FLASH storage

#pragma DATA_SECTION(dsp_signal_lookup, "SMAGIC")


# ifdef CREATE_DSP_SIGNAL_LOOKUP


DSP_SIG dsp_signal_lookup[NUM_SIGNALS] = {
	MAKE_DSP_SIG_ENTRY (analog.in[0], "In 0", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT1"), // 	DSP_SIG IN[0..7] MUST BE FIRST IN THIS LIST!!
	MAKE_DSP_SIG_ENTRY (analog.in[1], "In 1", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT2"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[2], "In 2", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT3"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[3], "In 3", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT4"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[4], "In 4", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT5"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[5], "In 5", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT6"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[6], "In 6", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT7"), // 	DSP_SIG IN[0..7]
	MAKE_DSP_SIG_ENTRY (analog.in[7], "In 7", "V", DSP32Qs15dot16TO_Volt, "Analog_IN", "ADC INPUT8"), // 	DSP_SIG IN[0..7] MUST BE at pos 8 IN THIS LIST!!
	MAKE_DSP_SIG_ENTRY (analog.counter[0], "Counter 0", "CNT", 1, "Counter", "FPGA based Counter Channel 1"),  // 	DSP_SIG Counter[0]
	MAKE_DSP_SIG_ENTRY (analog.counter[1], "Counter 1", "CNT", 1, "Counter", "FPGA based Counter Channel 2"), // 	DSP_SIG Counter[1]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_0A,     "LockIn A-0",   "*V",   DSP32Qs15dot16TO_Volt, "LockIn", "LockIn A 0 (average over full periods)"), //  DSP_SIG LockInA[0]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_1stA,   "LockIn A-1st", "*dV",  DSP32Qs15dot16TO_Volt, "LockIn", "LockIn A 1st order"), //  DSP_SIG LockInA[1]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_2ndA,   "LockIn A-2nd", "*ddV", DSP32Qs15dot16TO_Volt, "LockIn", "LockIn A 2nd oder"),  //  DSP_SIG LockInA[2]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_0B,     "LockIn B-0",   "*V",   DSP32Qs15dot16TO_Volt, "LockIn", "LockIn B 0 (average over full periods)"), //  DSP_SIG LockInB[0]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_1stB,   "LockIn B-1st", "*dV",  DSP32Qs15dot16TO_Volt, "LockIn", "LockIn B 1st order"), //  DSP_SIG LockInB[1]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_2ndB,   "LockIn B-2nd", "*ddV", DSP32Qs15dot16TO_Volt, "LockIn", "LockIn B 2nd order"), //  DSP_SIG LockInB[2]
	MAKE_DSP_SIG_ENTRY (probe.LockIn_ref,    "LockIn Ref",    "V",   DSP32Qs15dot0TO_Volt,  "LockIn", "LockIn Reference Sinewave (Modulation) (Internal Reference Signal)"), //  DSP_SIG LockInMod;
	MAKE_DSP_SIG_ENTRY (probe.PRB_ACPhaseA32,"LockIn Phase A","deg", 180./(2913*CPN(16)),   "LockIn", "DSP internal LockIn PhaseA32 watch"),    // DSP_SIG LockInPRB_ACPhaseA; #define PHASE_FACTOR_Q19   2913 = (1<<15)*SPECT_SIN_LEN/360/(1<<5)
	MAKE_DSP_SIG_ENTRY (analog.avg_signal,  "signal AVG-256", "V",   DSP32Qs15dot0TO_Volt/256.,                        "RMS", "Averaged signal from Analog AVG module"), // DSP_SIG MIX_0 AVG
        MAKE_DSP_SIG_ENTRY (analog.rms_signal,  "signal RMS-256", "V^2", (DSP32Qs15dot0TO_Volt*DSP32Qs15dot0TO_Volt/256.), "RMS", "RMS signal from Analog AVG module"), // DSP_SIG MIX_0 RMS
	MAKE_DSP_SIG_ENTRY (z_servo.control,    "Z Servo",      "V", DSP32Qs15dot16TO_Volt, "Z_Servo", "Z-Servo output"), // 	DSP_SIG Z_servo
	MAKE_DSP_SIG_ENTRY (z_servo.neg_control,"Z Servo Neg",  "V", DSP32Qs15dot16TO_Volt, "Z_Servo", "-Z-Servo output"), // 	DSP_SIG Z_servo
	MAKE_DSP_SIG_ENTRY (z_servo.watch,      "Z Servo Watch", "B",                  1, "Z_Servo", "Z-Servo status (boolean)"), // 	DSP_SIG Z_servo watch activity
	MAKE_DSP_SIG_ENTRY (m_servo.control,    "M Servo",      "V", DSP32Qs15dot16TO_Volt, "M_Servo", "M-Servo output"), // 	DSP_SIG M_servo
	MAKE_DSP_SIG_ENTRY (m_servo.neg_control,"M Servo Neg",  "V", DSP32Qs15dot16TO_Volt, "M_Servo", "-M-Servo output"), // 	DSP_SIG M_servo
	MAKE_DSP_SIG_ENTRY (m_servo.watch,      "M Servo Watch", "B",                  1, "M_Servo", "M-Servo statuis (boolean)"), // 	DSP_SIG M_servo watch activity
        MAKE_DSP_SIG_ENTRY (analog.wave[0], "Wave X", "V", DSP32Qs15dot0TO_Volt, "Coarse", "Wave generator: Wave-X (=WaveCh0 (coarse motions)"), // 	DSP_SIG Wave X (coarse wave form out "X");
        MAKE_DSP_SIG_ENTRY_VECTOR (6, analog.wave[0], "WaveCh", "V", DSP32Qs15dot0TO_Volt, "Coarse", "Wave generator: Wave-Y (coarse motions)"), // 	DSP_SIG Wave X,Y,...=WaveCh0..5 (coarse wave form out "Y");
        MAKE_DSP_SIG_ENTRY (autoapp.count_axis[0], "Count Axis 0", "1",     1, "Coarse", "Coarse Step Counter Axis 0 (X)"), // 	DSP_SIG Count Axis [0]
        MAKE_DSP_SIG_ENTRY (autoapp.count_axis[1], "Count Axis 1", "1",     1, "Coarse", "Coarse Step Counter Axis 1 (Y)"), // 	DSP_SIG Count Axis [1]
        MAKE_DSP_SIG_ENTRY (autoapp.count_axis[2], "Count Axis 2", "1",     1, "Coarse", "Coarse Step Counter Axis 2 (Z)"), // 	DSP_SIG Count Axis [2]
	MAKE_DSP_SIG_ENTRY (analog.bias,        "Bias",        "V", DSP32Qs15dot16TO_Volt, "Control", "DSP Bias Voltage reference following smoothly the Bias Adjuster"),  //   DSP_SIG control_Bias;
	MAKE_DSP_SIG_ENTRY (analog.bias_adjust, "Bias Adjust", "V", DSP32Qs15dot16TO_Volt, "Control", "Bias Adjuster (Bias Voltage) setpoint given by user interface"),  //   DSP_SIG adjusted_Bias;
	MAKE_DSP_SIG_ENTRY (analog.motor,       "Motor",       "V", DSP32Qs15dot16TO_Volt, "Control", "Motor Voltage (auxillary output shared with PLL excitiation if PAC processing is enabled!)"), //	DSP_SIG control_Motor;
	MAKE_DSP_SIG_ENTRY (analog.noise,       "Noise",        "1",                  1, "Control", "White Noise Generator"), // 	DSP_SIG value_NOISE;
	MAKE_DSP_SIG_ENTRY (analog.vnull,       "Null-Signal",  "0",                  1, "Control", "Null Signal used to fix any module input at Zero"), // 	DSP_SIG value_NULL;
	MAKE_DSP_SIG_ENTRY (probe.AC_amp,       "AC Ampl",     "V",  DSP32Qs15dot0TO_Volt, "Control", "AC Amplitude Control for Bias modulation"), // 	DSP_SIG Ac Ampl (Bias);
	MAKE_DSP_SIG_ENTRY (probe.AC_amp_aux,   "AC Ampl Aux", "V",  DSP32Qs15dot0TO_Volt, "Control", "AC Amplitude Control (auxillary channel or as default used for Z modulation)"), // 	DSP_SIG Ac Ampl (Z);
	MAKE_DSP_SIG_ENTRY (probe.noise_amp,    "Noise Ampl",  "V",  DSP32Qs15dot0TO_Volt, "Control", "Noise Amplitiude Control"), // 	DSP_SIG Noise Ampl;
	MAKE_DSP_SIG_ENTRY (probe.state,        "LockIn State",  "X",                 1, "Control", "LockIn Status watch"), // 	DSP_SIG Probe / LockIn State;
	MAKE_DSP_SIG_ENTRY (state.DSP_time, "TIME TICKS", "s", 1./150000., "DSP", "DSP TIME TICKS: real time DSP time based on 150kHz data processing loop for one tick. 32bit free running"), // DSP TIME -- DSP clock
	MAKE_DSP_SIG_ENTRY (analog.out[0].s, "Out 0", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 1"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[1].s, "Out 1", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 2"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[2].s, "Out 2", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 3"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[3].s, "Out 3", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 4"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[4].s, "Out 4", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 5"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[5].s, "Out 5", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 6"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[6].s, "Out 6", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 7"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[7].s, "Out 7", "V", DSP32Qs15dot16TO_Volt, "Analog_OUT", "DAC OUTPUT 8"), // 	DSP_SIG OUT[0..7]; 
	MAKE_DSP_SIG_ENTRY (analog.out[8].s, "Wave Out 8", "V", DSP32Qs15dot0TO_Volt, "Analog_OUT", "VIRTUAL OUTPUT 8 (Wave X default)"), // 	DSP_SIG OUT[8]; 
	MAKE_DSP_SIG_ENTRY (analog.out[9].s, "Wave Out 9", "V", DSP32Qs15dot0TO_Volt, "Analog_OUT", "VIRTUAL OUTPUT 9 (Wave Y default)"), // 	DSP_SIG OUT[9]; 
	MAKE_DSP_SIG_ENTRY (state.mode,         "State mode",      "X", 1, "Process_Control", "DSP statmachine status"), // DSP_SIG;
	MAKE_DSP_SIG_ENTRY (wavegen.pflg,       "AutoApp pflag",   "X", 1, "Process_Control", "Auto Approach process flag"), // DSP_SIG;
	MAKE_DSP_SIG_ENTRY (CR_generic_io.pflg, "GenericIO pflag", "X", 1, "Process_Control", "Generic IO process flag"), // DSP_SIG;
	MAKE_DSP_SIG_ENTRY (CR_out_pulse.pflg,  "IO Pulse pflag",  "X", 1, "Process_Control", "IO pulse generator process flag"), // DSP_SIG;
	MAKE_DSP_SIG_ENTRY (probe.gpio_data,    "GPIO data",       "X", 1, "Process_Control", "GPIO data-in is read via VP if GPIO READ option is enabled"), // DSP_SIG;
	MAKE_DSP_SIG_ENTRY_VECTOR (32, user_input_signal_array[0], "user signal array",  "xV", DSP32Qs15dot16TO_Volt, "Control", "user signal input value array [32]"), // DSP_SIG
	MAKE_DSP_SIG_ENTRY_END ("END OF SIGNALS", "NA")  // END MARKING
};

# endif

#endif

/* END DSP_SIGNALS */
