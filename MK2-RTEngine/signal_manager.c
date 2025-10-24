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


extern ANALOG_VALUES    analog;


#pragma CODE_SECTION(adjust_signal_input, ".text:slow")
void adjust_signal_input (){
	int is_analog;
	is_analog = 0;
	// full sanity check for signal id here

	// a few FLASH table managemnt and generic FLASH support tools
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_ID){
		sig_mon.signal_id = restore_configuration_from_flash();
		sig_mon.mindex = -10;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_STORE_TO_FLASH_ID){
		sig_mon.signal_id = store_configuration_to_flash();
		sig_mon.mindex = -11;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_ERASE_FLASH_ID){
		flash_erase(); // erase sector
		sig_mon.mindex = -12;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_SEEKRW_FLASH_ID){
		flash_seek(sig_mon.mindex, 'r'); // seek
		flash_seek(sig_mon.mindex, 'w'); // seek
		sig_mon.mindex = -13;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_READ_FLASH_ID){
		sig_mon.signal_id = flash_read16(); // read
		sig_mon.mindex = -14;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_WRITE_FLASH_ID){
		flash_write16(sig_mon.mindex); // write -- must erase before!
		sig_mon.mindex = -15;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_TEST0_FLASH_ID){
		TestFlash_HL ();
		sig_mon.mindex = -20;
		return;
	}
	if (sig_mon.signal_id == DSP_SIGNAL_TABLE_TEST1_FLASH_ID){
		flash_seek (0, 'w'); // seek to GXSM flash sector/address
		flash_erase(); // erase sector

		// store FLASH HEADER informations:
		flash_write16 (FB_SPM_FLASHBLOCK_IDENTIFICATION_A);
		flash_write16 (FB_SPM_FLASHBLOCK_IDENTIFICATION_B);
		sig_mon.mindex = -21;
		return;
	}

	if (sig_mon.signal_id == DSP_SIGNAL_NULL_POINTER_REQUEST_ID){ // NULL pointer requested, allowed for some signals adjusted here
		switch (sig_mon.mindex){
		case 0: setup_default_signal_configuration(); break; // revert to power up default
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_A_INPUT_ID: analog.out[0].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_B_INPUT_ID: analog.out[0].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_A_INPUT_ID: analog.out[1].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_B_INPUT_ID: analog.out[1].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_A_INPUT_ID: analog.out[2].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_B_INPUT_ID: analog.out[2].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_A_INPUT_ID: analog.out[3].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_B_INPUT_ID: analog.out[3].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_A_INPUT_ID: analog.out[4].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_B_INPUT_ID: analog.out[4].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_A_INPUT_ID: analog.out[5].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_B_INPUT_ID: analog.out[5].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_A_INPUT_ID: analog.out[6].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_B_INPUT_ID: analog.out[6].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_A_INPUT_ID: analog.out[7].smac_a_fac_q15_p = NULL; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_B_INPUT_ID: analog.out[7].smac_b_fac_q15_p = NULL; break;
		case DSP_SIGNAL_SCO1_INPUT_ID: sco_s[0].in = NULL; break;
		case DSP_SIGNAL_SCO2_INPUT_ID: sco_s[1].in = NULL; break;
		default:
			sig_mon.mindex = DSP_SIGNAL_ADJUST_INVALID_SIGNAL_INPUT_ERROR; 
			return; // invalid signal input id.
		}
		sig_mon.mindex = -1; // all good, done.
		return;
	}
	if ((sig_mon.signal_id & 0xffff) < 0){ // no good, abort
		sig_mon.mindex = DSP_SIGNAL_ADJUST_NEGID_ERROR;
		return;
	}
	if ((sig_mon.signal_id & 0xffff) >= NUM_SIGNALS){ // check if valid (in list) -- if no good, abort
		sig_mon.mindex = DSP_SIGNAL_ADJUST_INVALIDID_ERROR;
		return;
	}

	sig_mon.act_address_signal = dsp_signal_lookup[sig_mon.signal_id & 0xffff].p + ((sig_mon.signal_id & DSP_SIGNAL_VECTOR_ELEMENT_INDEX_REQUEST_MSK)>>16);

	if (sig_mon.signal_id < 8){ // is analog signal?
		is_analog = 1;
	}
	// monitor input?
	if (sig_mon.mindex >= 0 && sig_mon.mindex < NUM_MONITOR_SIGNALS){
		sig_mon.signal_p[sig_mon.mindex] = sig_mon.act_address_signal;
		sig_mon.act_address_input_set = sig_mon.signal_p[sig_mon.mindex];
	} else {
		sig_mon.act_address_input_set = (DSP_INT32_P) sig_mon.mindex; // too much code overhead, just keep ID here
		switch (sig_mon.mindex){
		case DSP_SIGNAL_Z_SERVO_INPUT_ID: z_servo.input = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_M_SERVO_INPUT_ID: m_servo.input = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_MIXER0_INPUT_ID: feedback_mixer.input_p[0] = sig_mon.act_address_signal; feedback_mixer.FB_IN_is_analog_flg[0] = is_analog; break;
		case DSP_SIGNAL_MIXER1_INPUT_ID: feedback_mixer.input_p[1] = sig_mon.act_address_signal; feedback_mixer.FB_IN_is_analog_flg[1] = is_analog; break;
		case DSP_SIGNAL_MIXER2_INPUT_ID: feedback_mixer.input_p[2] = sig_mon.act_address_signal; feedback_mixer.FB_IN_is_analog_flg[2] = is_analog; break;
		case DSP_SIGNAL_MIXER3_INPUT_ID: feedback_mixer.input_p[3] = sig_mon.act_address_signal; feedback_mixer.FB_IN_is_analog_flg[3] = is_analog; break;

		case DSP_SIGNAL_DIFF_IN0_ID: analog.diff_in_p[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_DIFF_IN1_ID: analog.diff_in_p[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_DIFF_IN2_ID: analog.diff_in_p[2] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_DIFF_IN3_ID: analog.diff_in_p[3] = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_SCAN_CHANNEL_MAP0_ID: scan.src_input[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP1_ID: scan.src_input[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP2_ID: scan.src_input[2] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP3_ID: scan.src_input[3] = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_LOCKIN_A_INPUT_ID: probe.LockIn_input[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_LOCKIN_B_INPUT_ID: probe.LockIn_input[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE0_INPUT_ID: probe.src_input[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE1_INPUT_ID: probe.src_input[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE2_INPUT_ID: probe.src_input[2] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE3_INPUT_ID: probe.src_input[3] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE0_CONTROL_ID: probe.prb_output[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE1_CONTROL_ID: probe.prb_output[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE2_CONTROL_ID: probe.prb_output[2] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE3_CONTROL_ID: probe.prb_output[3] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE_TRIGGER_INPUT_ID: probe.trigger_input = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_INPUT_ID: probe.limiter_input = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_UP_INPUT_ID: probe.limiter_updn[0] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_DN_INPUT_ID: probe.limiter_updn[1] = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_VECPROBE_TRACKER_INPUT_ID: probe.tracker_input = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH0_INPUT_ID:        analog.out[0].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH0_ADD_A_INPUT_ID:  analog.out[0].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH0_SUB_B_INPUT_ID:  analog.out[0].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_A_INPUT_ID: analog.out[0].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_B_INPUT_ID: analog.out[0].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH1_INPUT_ID:        analog.out[1].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH1_ADD_A_INPUT_ID:  analog.out[1].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH1_SUB_B_INPUT_ID:  analog.out[1].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_A_INPUT_ID: analog.out[1].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_B_INPUT_ID: analog.out[1].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH2_INPUT_ID:        analog.out[2].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH2_ADD_A_INPUT_ID:  analog.out[2].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH2_SUB_B_INPUT_ID:  analog.out[2].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_A_INPUT_ID: analog.out[2].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_B_INPUT_ID: analog.out[2].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH3_INPUT_ID:        analog.out[3].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH3_ADD_A_INPUT_ID:  analog.out[3].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH3_SUB_B_INPUT_ID:  analog.out[3].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_A_INPUT_ID: analog.out[3].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_B_INPUT_ID: analog.out[3].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH4_INPUT_ID:        analog.out[4].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH4_ADD_A_INPUT_ID:  analog.out[4].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH4_SUB_B_INPUT_ID:  analog.out[4].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_A_INPUT_ID: analog.out[4].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_B_INPUT_ID: analog.out[4].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH5_INPUT_ID:        analog.out[5].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH5_ADD_A_INPUT_ID:  analog.out[5].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH5_SUB_B_INPUT_ID:  analog.out[5].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_A_INPUT_ID: analog.out[5].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_B_INPUT_ID: analog.out[5].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH6_INPUT_ID:        analog.out[6].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH6_ADD_A_INPUT_ID:  analog.out[6].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH6_SUB_B_INPUT_ID:  analog.out[6].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_A_INPUT_ID: analog.out[6].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_B_INPUT_ID: analog.out[6].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH7_INPUT_ID:        analog.out[7].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH7_ADD_A_INPUT_ID:  analog.out[7].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH7_SUB_B_INPUT_ID:  analog.out[7].sub_b_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_A_INPUT_ID: analog.out[7].smac_a_fac_q15_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_B_INPUT_ID: analog.out[7].smac_b_fac_q15_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_OUTMIX_CH8_INPUT_ID:        analog.out[8].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH8_ADD_A_INPUT_ID:  analog.out[8].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH9_INPUT_ID:        analog.out[9].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH9_ADD_A_INPUT_ID:  analog.out[9].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH10_INPUT_ID:       analog.out[10].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH10_ADD_A_INPUT_ID: analog.out[10].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH11_INPUT_ID:       analog.out[11].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH11_ADD_A_INPUT_ID: analog.out[11].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH12_INPUT_ID:       analog.out[12].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH12_ADD_A_INPUT_ID: analog.out[12].add_a_p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH13_INPUT_ID:       analog.out[13].p = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_OUTMIX_CH13_ADD_A_INPUT_ID: analog.out[13].add_a_p = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_ANALOG_AVG_INPUT_ID:        analog.avg_input = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCOPE_SIGNAL1_INPUT_ID:     pSignal1 = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCOPE_SIGNAL2_INPUT_ID:     pSignal2 = sig_mon.act_address_signal; break;

		case DSP_SIGNAL_SCO1_INPUT_ID:               sco_s[0].in = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCO1_AMPLITUDE_INPUT_ID:     sco_s[0].amplitude = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCO2_INPUT_ID:               sco_s[1].in = sig_mon.act_address_signal; break;
		case DSP_SIGNAL_SCO2_AMPLITUDE_INPUT_ID:     sco_s[1].amplitude = sig_mon.act_address_signal; break;
 
		default:
			sig_mon.mindex = DSP_SIGNAL_ADJUST_INVALID_SIGNAL_ERROR; 
			return; // invalid signal input id.
		}
	}
	sig_mon.mindex = -1; // all good, done.
}

#pragma CODE_SECTION(query_signal_input, ".text:slow")
void query_signal_input (){
	// monitor input?
	if (sig_mon.mindex >= 0 && sig_mon.mindex < NUM_MONITOR_SIGNALS){
		sig_mon.act_address_signal = sig_mon.signal_p[sig_mon.mindex];
	} else {
		switch (sig_mon.mindex){
		case DSP_SIGNAL_Z_SERVO_INPUT_ID: sig_mon.act_address_signal = z_servo.input; break;
		case DSP_SIGNAL_M_SERVO_INPUT_ID: sig_mon.act_address_signal = m_servo.input; break;
		case DSP_SIGNAL_MIXER0_INPUT_ID: sig_mon.act_address_signal = feedback_mixer.input_p[0]; break;
		case DSP_SIGNAL_MIXER1_INPUT_ID: sig_mon.act_address_signal = feedback_mixer.input_p[1]; break;
		case DSP_SIGNAL_MIXER2_INPUT_ID: sig_mon.act_address_signal = feedback_mixer.input_p[2]; break;
		case DSP_SIGNAL_MIXER3_INPUT_ID: sig_mon.act_address_signal = feedback_mixer.input_p[3]; break;
			
		case DSP_SIGNAL_DIFF_IN0_ID: sig_mon.act_address_signal = analog.diff_in_p[0]; break;
		case DSP_SIGNAL_DIFF_IN1_ID: sig_mon.act_address_signal = analog.diff_in_p[1]; break;
		case DSP_SIGNAL_DIFF_IN2_ID: sig_mon.act_address_signal = analog.diff_in_p[2]; break;
		case DSP_SIGNAL_DIFF_IN3_ID: sig_mon.act_address_signal = analog.diff_in_p[3]; break;

		case DSP_SIGNAL_SCAN_CHANNEL_MAP0_ID: sig_mon.act_address_signal = scan.src_input[0]; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP1_ID: sig_mon.act_address_signal = scan.src_input[1]; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP2_ID: sig_mon.act_address_signal = scan.src_input[2]; break;
		case DSP_SIGNAL_SCAN_CHANNEL_MAP3_ID: sig_mon.act_address_signal = scan.src_input[3]; break;

		case DSP_SIGNAL_LOCKIN_A_INPUT_ID: sig_mon.act_address_signal = probe.LockIn_input[0]; break;
		case DSP_SIGNAL_LOCKIN_B_INPUT_ID: sig_mon.act_address_signal = probe.LockIn_input[1]; break;
		case DSP_SIGNAL_VECPROBE0_INPUT_ID: sig_mon.act_address_signal = probe.src_input[0]; break;
		case DSP_SIGNAL_VECPROBE1_INPUT_ID: sig_mon.act_address_signal = probe.src_input[1]; break;
		case DSP_SIGNAL_VECPROBE2_INPUT_ID: sig_mon.act_address_signal = probe.src_input[2]; break;
		case DSP_SIGNAL_VECPROBE3_INPUT_ID: sig_mon.act_address_signal = probe.src_input[3]; break;
		case DSP_SIGNAL_VECPROBE0_CONTROL_ID: sig_mon.act_address_signal = probe.prb_output[0]; break;
		case DSP_SIGNAL_VECPROBE1_CONTROL_ID: sig_mon.act_address_signal = probe.prb_output[1]; break;
		case DSP_SIGNAL_VECPROBE2_CONTROL_ID: sig_mon.act_address_signal = probe.prb_output[2]; break;
		case DSP_SIGNAL_VECPROBE3_CONTROL_ID: sig_mon.act_address_signal = probe.prb_output[3]; break;
		case DSP_SIGNAL_VECPROBE_TRIGGER_INPUT_ID: sig_mon.act_address_signal = probe.trigger_input; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_INPUT_ID: sig_mon.act_address_signal = probe.limiter_input; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_UP_INPUT_ID: sig_mon.act_address_signal = probe.limiter_updn[0]; break;
		case DSP_SIGNAL_VECPROBE_LIMITER_DN_INPUT_ID: sig_mon.act_address_signal = probe.limiter_updn[1]; break;
		case DSP_SIGNAL_VECPROBE_TRACKER_INPUT_ID: sig_mon.act_address_signal = probe.tracker_input; break;
		
		case DSP_SIGNAL_OUTMIX_CH0_INPUT_ID: sig_mon.act_address_signal =        analog.out[0].p; break;
		case DSP_SIGNAL_OUTMIX_CH0_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[0].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH0_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[0].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[0].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH0_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[0].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH1_INPUT_ID: sig_mon.act_address_signal =        analog.out[1].p; break;
		case DSP_SIGNAL_OUTMIX_CH1_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[1].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH1_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[1].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[1].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH1_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[1].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH2_INPUT_ID: sig_mon.act_address_signal =        analog.out[2].p; break;
		case DSP_SIGNAL_OUTMIX_CH2_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[2].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH2_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[2].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[2].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH2_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[2].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH3_INPUT_ID: sig_mon.act_address_signal =        analog.out[3].p; break;
		case DSP_SIGNAL_OUTMIX_CH3_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[3].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH3_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[3].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[3].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH3_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[3].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH4_INPUT_ID: sig_mon.act_address_signal =        analog.out[4].p; break;
		case DSP_SIGNAL_OUTMIX_CH4_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[4].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH4_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[4].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[4].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH4_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[4].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH5_INPUT_ID: sig_mon.act_address_signal =        analog.out[5].p; break;
		case DSP_SIGNAL_OUTMIX_CH5_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[5].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH5_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[5].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[5].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH5_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[5].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH6_INPUT_ID: sig_mon.act_address_signal =        analog.out[6].p; break;
		case DSP_SIGNAL_OUTMIX_CH6_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[6].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH6_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[6].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[6].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH6_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[6].smac_b_fac_q15_p; break;

		case DSP_SIGNAL_OUTMIX_CH7_INPUT_ID: sig_mon.act_address_signal =        analog.out[7].p; break;
		case DSP_SIGNAL_OUTMIX_CH7_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[7].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH7_SUB_B_INPUT_ID: sig_mon.act_address_signal =  analog.out[7].sub_b_p; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_A_INPUT_ID: sig_mon.act_address_signal = analog.out[7].smac_a_fac_q15_p; break;
		case DSP_SIGNAL_OUTMIX_CH7_SMAC_B_INPUT_ID: sig_mon.act_address_signal = analog.out[7].smac_b_fac_q15_p; break;
		
		case DSP_SIGNAL_OUTMIX_CH8_INPUT_ID: sig_mon.act_address_signal =        analog.out[8].p; break;
		case DSP_SIGNAL_OUTMIX_CH8_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[8].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH9_INPUT_ID: sig_mon.act_address_signal =        analog.out[9].p; break;
		case DSP_SIGNAL_OUTMIX_CH9_ADD_A_INPUT_ID: sig_mon.act_address_signal =  analog.out[9].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH10_INPUT_ID: sig_mon.act_address_signal =       analog.out[10].p; break;
		case DSP_SIGNAL_OUTMIX_CH10_ADD_A_INPUT_ID: sig_mon.act_address_signal = analog.out[10].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH11_INPUT_ID: sig_mon.act_address_signal =       analog.out[11].p; break;
		case DSP_SIGNAL_OUTMIX_CH11_ADD_A_INPUT_ID: sig_mon.act_address_signal = analog.out[11].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH12_INPUT_ID: sig_mon.act_address_signal =       analog.out[12].p; break;
		case DSP_SIGNAL_OUTMIX_CH12_ADD_A_INPUT_ID: sig_mon.act_address_signal = analog.out[12].add_a_p; break;
		case DSP_SIGNAL_OUTMIX_CH13_INPUT_ID: sig_mon.act_address_signal =       analog.out[13].p; break;
		case DSP_SIGNAL_OUTMIX_CH13_ADD_A_INPUT_ID: sig_mon.act_address_signal = analog.out[13].add_a_p; break;

		case DSP_SIGNAL_ANALOG_AVG_INPUT_ID:    sig_mon.act_address_signal = analog.avg_input; break;
		case DSP_SIGNAL_SCOPE_SIGNAL1_INPUT_ID: sig_mon.act_address_signal = pSignal1; break;
		case DSP_SIGNAL_SCOPE_SIGNAL2_INPUT_ID: sig_mon.act_address_signal = pSignal2; break;

		case DSP_SIGNAL_SCO1_INPUT_ID:           sig_mon.act_address_signal = sco_s[0].in; break;
		case DSP_SIGNAL_SCO1_AMPLITUDE_INPUT_ID: sig_mon.act_address_signal = sco_s[0].amplitude; break;
		case DSP_SIGNAL_SCO2_INPUT_ID:           sig_mon.act_address_signal = sco_s[1].in; break;
		case DSP_SIGNAL_SCO2_AMPLITUDE_INPUT_ID: sig_mon.act_address_signal = sco_s[1].amplitude; break;
 
		default:
			sig_mon.mindex = DSP_SIGNAL_ADJUST_INVALID_SIGNAL_ERROR; 
			return; // invalid signal input id.
		}
	}
	sig_mon.mindex = -1; // all good, done.
}

#pragma CODE_SECTION(store_configuration_to_flash, ".text:slow")
int store_configuration_to_flash(){
	int i, id, id_block;

	flash_seek (0, 'w'); // seek to GXSM flash sector/address
	flash_erase(); // erase sector

	// store FLASH HEADER informations:
	flash_write16 (FB_SPM_FLASHBLOCK_IDENTIFICATION_A);
	flash_write16 (FB_SPM_FLASHBLOCK_IDENTIFICATION_B);

	flash_write16 (FB_SPM_SOFT_ID);
	flash_write16 (FB_SPM_VERSION);

	flash_write16 (FB_SPM_DATE_YEAR);
	flash_write16 (FB_SPM_DATE_MMDD);

	flash_write16 (FB_SPM_SIGNAL_LIST_VERSION);
	flash_write16 (FB_SPM_SIGNAL_INPUT_VERSION);


	flash_write16 (NUM_SIGNALS);
	flash_write16 (LAST_INPUT_ID);

	flash_write16 (MAX_INPUT_NUMBER_LIMIT);
	flash_write16 (0xeffe); // INPUT_ID used as TABLE END MARK

	flash_write16 (0);
	flash_write16 (0);

	flash_write16 (0);
	flash_write16 (0);

	// query and iterate over all inputs, seek signal id, store found id combinations to flash
	i=0;
	for (id_block=0x0000; id_block < 0x8000; id_block += 0x1000){
		id = id_block;
		if (id >= 0x1000) // starting at 0xN001 except monitor signals.
			++id;
		do {
			sig_mon.mindex = id;
			query_signal_input (); // get actual address

			if (sig_mon.act_address_signal == NULL){
				flash_write16 (id);  // NULL POINTER: store sig_mon.mindex (INPUT ID) and DSP_SIGNAL_NULL_POINTER_REQUEST_ID for signal id
				flash_write16 (DSP_SIGNAL_NULL_POINTER_REQUEST_ID);
			}

			for (sig_mon.signal_id = 0; sig_mon.signal_id < NUM_SIGNALS; ++sig_mon.signal_id){
				if (sig_mon.act_address_signal == dsp_signal_lookup[sig_mon.signal_id].p){ // match with signal list to find signal id
					flash_write16 (id);    // store  sig_mon.mindex (INPUT ID) and sig_mon.signal_id (SIGNAL ID) pairs
					flash_write16 (sig_mon.signal_id);
					break;
				}
			}
			++id;
		} while (sig_mon.mindex == -1 && ++i < MAX_INPUT_NUMBER_LIMIT);
	}

	// store end table mark
	flash_write16 (0xeffe);
	flash_write16 (0xfeef);
	flash_write16 (0x0000);
	flash_write16 (0x0000);
	
	return i;
}

#pragma CODE_SECTION(restore_configuration_from_flash, ".text:slow")
int restore_configuration_from_flash(){
	int i;
	int id1, id2;
	int ret = -1;

	flash_seek (0, 'r');
	// check INPUT TABLE ID / DATE / VERSION.... for identification
	id1 = flash_read16();
	id2 = flash_read16();
	if (id1 != FB_SPM_FLASHBLOCK_IDENTIFICATION_A || id2 != FB_SPM_FLASHBLOCK_IDENTIFICATION_B)
		return DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_FLASH_BLOCKID_ERROR;

	id1=flash_read16();
	id2=flash_read16();
	if (id1 != FB_SPM_SOFT_ID || id2 != FB_SPM_VERSION)
		return DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_VERSION_MISMATCH_ERROR;

	id1=flash_read16();
	id2=flash_read16();
	if (id1 != FB_SPM_DATE_YEAR || id2 != FB_SPM_DATE_MMDD)  
		ret = DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_FLASH_DATE_WARNING;

	// most critical matches
	id1=flash_read16();
	id2=flash_read16();
	if (id1 != FB_SPM_SIGNAL_LIST_VERSION)
		return DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_SIGNAL_LIST_VERSION_MISMATCH;
	if (id2 != FB_SPM_SIGNAL_INPUT_VERSION)
		return DSP_SIGNAL_TABLE_RESTORE_FROM_FLASH_INPUT_LIST_VERSION_MISMATCH;
	
	// skip forward only
	id1=flash_read16();
	id2=flash_read16();
	id1=flash_read16();
	id2=flash_read16();

	id1=flash_read16();
	id2=flash_read16();
	id1=flash_read16();
	id2=flash_read16();

	i = 0;
	do {
		// read  sig_mon.mindex (INPUT ID) and sig_mon.signal_id (SIGNAL ID) pairs
		sig_mon.mindex    = flash_read16();
		sig_mon.signal_id = flash_read16();
		if (sig_mon.mindex == 0xeffe)
			break; // end mark
		adjust_signal_input (); // adjust signal
		// abort on 1st error
		//	} while (sig_mon.mindex == -1 && ++i < MAX_INPUT_NUMBER_LIMIT); // abort on 1st/any error -- max inputs set: 100
	} while (++i < MAX_INPUT_NUMBER_LIMIT); // try all

	return ret;
}

