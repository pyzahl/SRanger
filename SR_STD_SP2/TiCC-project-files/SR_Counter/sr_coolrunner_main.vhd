----------------------------------------------------------------------------------
-- Company:        BNL
-- Engineer:       Percy Zahl
-- 
-- Create Date:    11:34:30 02/23/2006 
-- Design Name:    CR_Parallel & Counter
-- Module Name:    sr_coolrunner_main - Behavioral 
-- Project Name:   GXSM
-- Target Devices: SignalRanger CoolRunner XPLA3
-- Tool versions:  Xilinx ISE 8.1
-- Description:    Parallel IO Interface 
--                 with 3x16bit digital In/Out ports, 2x8bit Latched (STRB_H,L) In
--                 and 2x16bit Out, 1x9bit out
--                 and Counter/Timer
--                 32bit Event Counter with HW-Gate plus Gate time control by 16bit Gatetimer
--                 -> INT3 notification, Polling option
--
-- Dependencies:   --**--
--
-- Revision: 0.00
-- Revision 0.01 - File Created
-- Additional Comments: 
-- 
-- TARGET PROJECT: CMA/AES/SPALEED/any other event source
--
-- SRanger and Gxsm - Gnome X Scanning Microscopy Project
-- universal STM/AFM/SARLS/SPALEED/... controlling and
-- data analysis software
--
-- ====================================================================
--
-- Copyright (C) 2006 Percy Zahl
--
-- Authors: Percy Zahl <zahl@users.sf.net>
-- WWW Home:
-- DSP part:  http://sranger.sf.net
-- Gxsm part: http://gxsm.sf.net
--
-- This program is free software; you can redistribute it and/or modify
-- it under the terms of the GNU General Public License as published by
-- the Free Software Foundation; either version 2 of the License, or
-- (at your option) any later version.
--
-- This program is distributed in the hope that it will be useful,
-- but WITHOUT ANY WARRANTY; without even the implied warranty of
-- MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
-- GNU General Public License for more details.
--
-- You should have received a copy of the GNU General Public License
-- along with this program; if not, write to the Free Software
-- Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.
--
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;

---- Uncomment the following library declaration if instantiating
---- any Xilinx primitives in this code.
--library UNISIM;
--use UNISIM.VComponents.all;

-- SR parallel & counter main implementation
-- counter usese Port_IN_2(0) as Event Clock
entity sr_coolrunner_main is
	Port ( 
		PORT_IN_0 : in  STD_LOGIC_VECTOR (15 downto 0);
		PORT_IN_1 : in  STD_LOGIC_VECTOR (15 downto 0);
--		PORT_IN_2 : in  STD_LOGIC_VECTOR (15 downto 0);
--	   IO2_STRB_L : in  STD_LOGIC;
--	   IO2_STRB_H : in  STD_LOGIC;
		PORT_OUT_0 : out  STD_LOGIC_VECTOR (15 downto 0);
		PORT_OUT_1 : out  STD_LOGIC_VECTOR (15 downto 0);
		PORT_OUT_2 : out  STD_LOGIC_VECTOR (8 downto 0); -- only 8 downto 0 used.

		DATA : inout  STD_LOGIC_VECTOR (15 downto 0);
		ADDRESS : in  STD_LOGIC_VECTOR (3 downto 0);
		TOUT0 : in  STD_LOGIC;
		ISQ : in  STD_LOGIC;
		RW : in  STD_LOGIC;
		IOSTRB : in  STD_LOGIC;
		INT3 : out  STD_LOGIC
	);
end sr_coolrunner_main;

architecture Structure of sr_coolrunner_main is

	component sr_counter	
		Port (
			CLOCK : in  STD_LOGIC;
			GATE : in  STD_LOGIC;
			RESET : in STD_LOGIC;
			STOP : in STD_LOGIC;
			COUNT : out std_logic_vector(31 downto 0)
	);
	end component;
	
	component sr_gatecontrol
		Port (
			CLOCK : in  STD_LOGIC;
			GATE : in  STD_LOGIC;
			RESTART_VERY_FAST : in STD_LOGIC;
			RESTART_FAST : in STD_LOGIC;
			RESTART_SLOW : in STD_LOGIC;
			GATETIMECOUNT : in std_logic_vector(15 downto 0);
			STOP : out STD_LOGIC;
			POLL : out STD_LOGIC
	);
	end component;
	
	component sr_parallel_in8_strb
		Port (
			IO_STRB : in STD_LOGIC;
			PORT_IN8 : in STD_LOGIC_VECTOR (7 downto 0);
			DATA8 : out STD_LOGIC_VECTOR (7 downto 0)
		);
	end component;

	component sr_parallel_in16
		Port (
			PORT_IN16 : in STD_LOGIC_VECTOR (15 downto 0);
			DATA16 : out STD_LOGIC_VECTOR (15 downto 0)
		);
	end component;

	component sr_parallel_out16
		Port (
			PORT_OUT16 : out STD_LOGIC_VECTOR (15 downto 0);
			DATA16 : in STD_LOGIC_VECTOR (15 downto 0)
		);
	end component;
	
	component sr_parallel_out9
		Port (
			PORT_OUT9 : out STD_LOGIC_VECTOR (8 downto 0);
			DATA16 : in STD_LOGIC_VECTOR (15 downto 0)
		);
	end component;
	
	component sr_dsp_bus_interface
		Port (
			DATA : inout  STD_LOGIC_VECTOR (15 downto 0);
			ADDRESS : in  STD_LOGIC_VECTOR (3 downto 0);
			ISQ : in  STD_LOGIC;
			RW : in  STD_LOGIC;
			IOSTRB : in  STD_LOGIC;
			REG0 : in  STD_LOGIC_VECTOR (15 downto 0);
			REG1 : in  STD_LOGIC_VECTOR (15 downto 0);
--			REG2 : in  STD_LOGIC_VECTOR (15 downto 0);
			REG3 : in  STD_LOGIC_VECTOR (15 downto 0);
			REG4 : out  STD_LOGIC_VECTOR (15 downto 0);
			REG5 : out STD_LOGIC_VECTOR (15 downto 0);
			REG6 : out STD_LOGIC_VECTOR (15 downto 0);
			REG7 : in STD_LOGIC_VECTOR (15 downto 0);
			REG8 : in STD_LOGIC_VECTOR (15 downto 0);
			REG9 : out STD_LOGIC_VECTOR (15 downto 0);
			REGA : out STD_LOGIC_VECTOR (15 downto 0)
		);
	end component;

	component sr_intcontrol
		Port (
			INT_EN : in STD_LOGIC;
			STOP : in STD_LOGIC;
			CLOCK : in STD_LOGIC;
			INT_LINE : out STD_LOGIC
		);
	end component;

	signal D16_0 : STD_LOGIC_VECTOR (15 downto 0);
	signal D16_1 : STD_LOGIC_VECTOR (15 downto 0);
--	signal D16_2 : STD_LOGIC_VECTOR (15 downto 0);
	signal STATUS : STD_LOGIC_VECTOR (15 downto 0);
	signal D16_4 : STD_LOGIC_VECTOR (15 downto 0);
	signal D16_5 : STD_LOGIC_VECTOR (15 downto 0);
	signal D16_6 : STD_LOGIC_VECTOR (15 downto 0);

	signal COUNT : STD_LOGIC_VECTOR (31 downto 0) := x"00000000";
	signal CTRL : STD_LOGIC_VECTOR (15 downto 0) := x"0000";
	signal GATECOUNT : STD_LOGIC_VECTOR (15 downto 0) := x"0000";
	signal STOP : STD_LOGIC := '1';

--
-- CoolRunner Parallel + Counter with Gate Timer Implementaion
--
begin
		PAR_IN_0: sr_parallel_in16 port map (PORT_IN16 => PORT_IN_0, DATA16 => D16_0);
		PAR_IN_1: sr_parallel_in16 port map (PORT_IN16 => PORT_IN_1, DATA16 => D16_1);
--		PAR_IN_2: sr_parallel_in16 port map (PORT_IN16 => PORT_IN_2, DATA16 => D16_2);
--		PAR_IN_2L: sr_parallel_in8_strb port map (IO_STRB => IO2_STRB_L, PORT_IN8 => PORT_IN_2(7 downto 0), DATA8 => D16_2(7 downto 0));
--		PAR_IN_2H: sr_parallel_in8_strb port map (IO_STRB => IO2_STRB_H, PORT_IN8 => PORT_IN_2(15 downto 8), DATA8 => D16_2(15 downto 8));

		PAR_OUT_0: sr_parallel_out16 port map (PORT_OUT16 => PORT_OUT_0, DATA16 => D16_4);
		PAR_OUT_1: sr_parallel_out16 port map (PORT_OUT16 => PORT_OUT_1, DATA16 => D16_5);
		PAR_OUT_2: sr_parallel_out9 port map (PORT_OUT9 => PORT_OUT_2, DATA16 => D16_6);

		COUNTER_0: sr_counter port map (
								CLOCK => PORT_IN_0(0), -- Event Clock IN at Port0-0
								GATE => PORT_IN_0(1),  -- Hard Gate IN at Port0-1
								RESET => CTRL(0),      -- Reset Counter: CTRL-Reg(0)
								STOP => STOP, COUNT => COUNT);
								
		GATE_CTRL_0: sr_gatecontrol port map (
								CLOCK => TOUT0,        -- Gate Timer time base, assumes 20ns clock from TOUT0
								GATE => PORT_IN_0(1),  -- Hard Gate for Timer, puts gate time in hold
								RESTART_VERY_FAST => CTRL(1), -- Restart Gate Timer in Very Fast Mode "20ns" base
								RESTART_FAST => CTRL(2),      -- Restart Gate Timer in Fast Mode "10us" base
								RESTART_SLOW => CTRL(3),      -- Restart Gate Timer in Slow Mode "1ms" base
								GATETIMECOUNT => GATECOUNT,   -- Time to set timer to at restart
								STOP => STOP,
								POLL => STATUS(0));    -- Status of timer, elapsed flag

		INT3_CTRL: sr_intcontrol port map (
								INT_EN => CTRL(4),     -- Interrupt INT3 enable flag
								STOP => STOP, CLOCK => TOUT0, INT_LINE => INT3);

		DSP_INTERFACE: sr_dsp_bus_interface port map (DATA => DATA, ADDRESS => ADDRESS, 
								ISQ => ISQ, 
								RW => RW, IOSTRB => IOSTRB,
								REG0 => D16_0, -- IN_P0 (16bit)
								REG1 => D16_1, -- IN_P1 (16bit)
--								REG2 => D16_2, -- IN_P2/STRB_H/L (8bit lo, 8bit hi strb)
								REG3 => STATUS, -- ID & Status -- Bit0: Poll StopBit
								REG4 => D16_4, -- OUT_P0 (16bit)
								REG5 => D16_5, -- OUT_P1 (16bit)
								REG6 => D16_6, -- OUT_P2 (lower 9bit)
								REG7 => COUNT (15 downto 0), -- COUNT L
								REG8 => COUNT (31 downto 16), -- COUNT H
								REG9 => CTRL, -- COUNTER CONTROL REGISTER -- Bit0: Reset, 1,2,3 Restart, 4: INT_EN
								REGA => GATECOUNT -- GATE COUNT i.e. TIME, in TOUT0 ticks
								);

end Structure;

