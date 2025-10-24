----------------------------------------------------------------------------------
-- Company:        BNL
-- Engineer:       Percy Zahl
-- 
-- Create Date:    14:28:13 02/24/2006 
-- Design Name: 
-- Module Name:    sr_counter - Behavioral 
-- Project Name: 
-- Target Devices: 
-- Tool versions: 
-- Description: 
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
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;

---- Uncomment the following library declaration if instantiating
---- any Xilinx primitives in this code.
--library UNISIM;
--use UNISIM.VComponents.all;

entity sr_gatecontrol is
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
end sr_gatecontrol;

architecture sr_gatecontrol_1 of sr_gatecontrol is
begin
	gate_gen: process (CLOCK, RESTART_VERY_FAST, RESTART_FAST, RESTART_SLOW, GATE, GATETIMECOUNT)
		variable div: std_logic_vector(15 downto 0); -- ??? how long valid ???
		variable pre: std_logic_vector(15 downto 0); -- ??? how long valid ???
		variable cnt: std_logic_vector(15 downto 0); -- ??? how long valid ???
	begin
		if RESTART_VERY_FAST='1' then 
			cnt := GATETIMECOUNT; 
			div := x"0001"; -- 1 x 20ns -> 20ns min gate time : max 1'300us gate
			pre := div;
			STOP <= '0';
			POLL <= '0';
		elsif RESTART_FAST='1' then 
			cnt := GATETIMECOUNT; 
			div := x"01F4"; -- 500 x 20ns -> 10us min gate time : max 650ms gate
			pre := div;
			STOP <= '0';
			POLL <= '0';
		elsif RESTART_SLOW='1' then 
			cnt := GATETIMECOUNT; 
			div := x"C350"; -- 50000 x 20ns -> 1ms min gate time : max 65'000ms gate
			pre := div;
			STOP <= '0';
			POLL <= '0';
		elsif cnt = x"0000" then 
			STOP <= '1';
			POLL <= '1';
		elsif CLOCK='1' and CLOCK'event and GATE='1' then
			pre := pre - 1;
			if pre = x"0000" then 
				pre := div;
				cnt := cnt - 1;
			end if;
		end if;
	end process;					
end sr_gatecontrol_1;

