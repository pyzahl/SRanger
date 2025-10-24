
--------------------------------------------------------------------------------
-- Company:       BNL
-- Engineer:      Percy Zahl
--
-- Create Date:   11:54:59 03/03/2006
-- Design Name:   sr_coolrunner_main
-- Module Name:   sr_counter_testbench.vhd
-- Project Name:  SR_Counter
-- Target Device:  
-- Tool versions:  
-- Description:   
-- 
-- VHDL Test Bench Created by ISE for module: sr_coolrunner_main
--
-- Dependencies:
-- 
-- Revision:
-- Revision 0.01 - File Created
-- Additional Comments:
--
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
--------------------------------------------------------------------------------
LIBRARY ieee;
USE ieee.std_logic_1164.ALL;
USE ieee.std_logic_unsigned.all;
USE ieee.numeric_std.ALL;

ENTITY sr_counter_testbench_vhd IS
END sr_counter_testbench_vhd;

ARCHITECTURE behavior OF sr_counter_testbench_vhd IS 

	-- Component Declaration for the Unit Under Test (UUT)
	COMPONENT sr_coolrunner_main
	PORT(
		PORT_IN_0 : IN std_logic_vector(15 downto 0);
		PORT_IN_1 : IN std_logic_vector(15 downto 0);
--		PORT_IN_2 : IN std_logic_vector(15 downto 0);
--		IO2_STRB_L : IN std_logic;
--		IO2_STRB_H : IN std_logic;
		ADDRESS : IN std_logic_vector(3 downto 0);
		TOUT0 : IN std_logic;
		ISQ : IN std_logic;
		RW : IN std_logic;
		IOSTRB : IN std_logic;    
		DATA : INOUT std_logic_vector(15 downto 0);      
		PORT_OUT_0 : OUT std_logic_vector(15 downto 0);
		PORT_OUT_1 : OUT std_logic_vector(15 downto 0);
		PORT_OUT_2 : OUT std_logic_vector(8 downto 0);
		INT3 : OUT std_logic
		);
	END COMPONENT;

	--Inputs
--	SIGNAL IO2_STRB_L :  std_logic := '0';
--	SIGNAL IO2_STRB_H :  std_logic := '0';
	SIGNAL TOUT0 :  std_logic := '0';
	SIGNAL ISQ :  std_logic := '0';
	SIGNAL RW :  std_logic := '0';
	SIGNAL IOSTRB :  std_logic := '0';
	SIGNAL PORT_IN_0 :  std_logic_vector(15 downto 0) := (others=>'0');
	SIGNAL PORT_IN_1 :  std_logic_vector(15 downto 0) := (others=>'0');
--	SIGNAL PORT_IN_2 :  std_logic_vector(15 downto 0) := (others=>'0');
	SIGNAL ADDRESS :  std_logic_vector(3 downto 0) := (others=>'0');

	--BiDirs
	SIGNAL DATA :  std_logic_vector(15 downto 0);

	--Outputs
	SIGNAL PORT_OUT_0 :  std_logic_vector(15 downto 0);
	SIGNAL PORT_OUT_1 :  std_logic_vector(15 downto 0);
	SIGNAL PORT_OUT_2 :  std_logic_vector(8 downto 0);
	SIGNAL INT3 :  std_logic;

	-- other
	SIGNAL WATCH :  std_logic_vector(31 downto 0);

BEGIN

	-- Instantiate the Unit Under Test (UUT)
	uut: sr_coolrunner_main PORT MAP(
		PORT_IN_0 => PORT_IN_0,
		PORT_IN_1 => PORT_IN_1,
--		PORT_IN_2 => PORT_IN_2,
--		IO2_STRB_L => IO2_STRB_L,
--		IO2_STRB_H => IO2_STRB_H,
		PORT_OUT_0 => PORT_OUT_0,
		PORT_OUT_1 => PORT_OUT_1,
		PORT_OUT_2 => PORT_OUT_2,
		DATA => DATA,
		ADDRESS => ADDRESS,
		TOUT0 => TOUT0,
		ISQ => ISQ,
		RW => RW,
		IOSTRB => IOSTRB,
		INT3 => INT3
	);

	refclock: process
		variable clktmp: std_logic := '0';
	begin
		clktmp := not clktmp;
		TOUT0 <= clktmp;
		wait for 45ns;
	end process;

	eventclock: process
		variable evtmp: std_logic := '0';
	begin
		evtmp := not evtmp;
		PORT_IN_0(0) <= evtmp;
		wait for 5ns;
		evtmp := not evtmp;
		PORT_IN_0(0) <= evtmp;
		wait for 25ns;	
	end process;

	tb : PROCESS
	BEGIN

		-- Wait 100 ns for global reset to finish
		wait for 100 ns;
		
		-- init DSP bus, gate
		RW <= '1';
		ISQ <= '1';
		IOSTRB <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		PORT_IN_0(1) <= '1'; -- open Gate
		
		wait for 50ns;

		-- Place stimulus here

		-- Bus Write Cycle, Port Test
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"4"; -- P0 out
		wait for 3ns;
		DATA <= x"1234";
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 50ns;

		-- Bus Write Cycle, Port Test
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"5"; -- P1 out
		wait for 3ns;
		DATA <= x"0100";
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 50ns;



		-- Bus Write Cycle, reset
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"a"; -- GATECOUNT
		wait for 3ns;
		DATA <= x"0002"; -- counting time
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"9"; -- CTRL
		wait for 3ns;
		DATA(0) <= '1'; -- reset counter
		DATA(1) <= '1'; -- restart timer fast
		DATA(2) <= '0'; -- --not slow
		DATA(4) <= '1'; -- Int3_EN
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"9"; -- CTRL
		wait for 3ns;
		DATA(0) <= '0'; -- Go
		DATA(1) <= '0'; -- Go
		DATA(2) <= '0'; -- Go
		DATA(4) <= '1'; -- Int3_EN
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait until INT3 = '0'; -- wait for INT3

		-- read Count AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA to WATCH
		RW <= '1';
		ISQ <= '0';
		ADDRESS <= x"7"; -- L
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		WATCH(15 downto 0) <= DATA;
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

		RW <= '1';
		ISQ <= '0';
		ADDRESS <= x"8"; -- H
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		WATCH(31 downto 16) <= DATA;
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		-- mirror output: count AAAAAAAAAAAAAAAAAAAAAAAAAAA to P0

		wait for 10ns;
-- P0 out dataL
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"4";
		wait for 3ns;
		DATA <= WATCH(15 downto 0);
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

-- P1 out dataH
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"5";
		wait for 3ns;
		DATA <= WATCH(31 downto 16);
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

-- ----------------------

		-- initialte Count BBBBBBBBBBBBBBBBBBBBBBBBB test run

		-- Place stimulus here
		-- Bus Write Cycle, reset
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"a"; -- GATECOUNT
		wait for 3ns;
		DATA <= x"0010"; -- counting time
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"9"; -- CTRL
		wait for 3ns;
		DATA(0) <= '1'; -- reset counter
		DATA(1) <= '1'; -- restart timer fast
		DATA(2) <= '0'; -- --not slow
		DATA(4) <= '1'; -- Int3_EN
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate
		ISQ <= '1';

		wait for 10ns;

		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"9"; -- CTRL
		wait for 3ns;
		DATA(0) <= '0'; -- Go
		DATA(1) <= '0'; -- Go
		DATA(2) <= '0'; -- Go
		DATA(4) <= '1'; -- Int3_EN
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate
		ISQ <= '1';

		wait until INT3 = '0'; -- wait for count B to be done BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB

		-- read back count BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB
	
		RW <= '1';
		ISQ <= '0';
		ADDRESS <= x"7"; -- Count L
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		WATCH(15 downto 0) <= DATA;
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

		RW <= '1';
		ISQ <= '0';
		ADDRESS <= x"8"; -- Count H
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		WATCH(31 downto 16) <= DATA;
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;

-- mirror count BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB to P0
-- P0 out dataL
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"4";
		wait for 3ns;
		DATA <= WATCH(15 downto 0);
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 100ns;
		ISQ <= '1';
		wait for 100ns;

-- P1 out dataH
		RW <= '0';
		ISQ <= '0';
		ADDRESS <= x"5";
		wait for 3ns;
		DATA <= WATCH(31 downto 16);
		wait for 3ns;
		IOSTRB <= '0';
		wait for 3ns;
		RW <= '1';
		IOSTRB <= '1';
		ISQ <= '1';
		DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate

		wait for 10ns;


		wait; -- will wait forever
	END PROCESS;

END;
