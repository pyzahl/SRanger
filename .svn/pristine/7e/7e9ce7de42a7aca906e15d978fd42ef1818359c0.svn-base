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

entity sr_intcontrol is
	Port (
		INT_EN : in STD_LOGIC;
		STOP : in STD_LOGIC;
		CLOCK : in STD_LOGIC;
		INT_LINE : out STD_LOGIC
	);
end sr_intcontrol;

architecture sr_intcontrol_1 of sr_intcontrol is
begin
	intctrl: process (INT_EN, STOP, CLOCK)
		variable intl: std_logic;
		variable ii: std_logic := '0';
	begin
		if INT_EN='0' or STOP='0' then
			intl := '1'; ii := '1';
		elsif INT_EN = '1' and STOP = '1' and ii = '1' then 
			intl := '0'; -- tw(INTH)A = 4H ns MIN (40ns@100MHz)
			ii := '0';
		else
			intl := '1';
		end if;
		INT_LINE <= intl;
	end process;					
end sr_intcontrol_1;

