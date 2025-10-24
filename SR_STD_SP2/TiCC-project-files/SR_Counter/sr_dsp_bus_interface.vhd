----------------------------------------------------------------------------------
-- Company:        BNL
-- Engineer:       Percy Zahl
-- 
-- Create Date:    14:35:33 02/24/2006 
-- Design Name: 
-- Module Name:    sr_dsp_bus_interface - Behavioral 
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

entity sr_dsp_bus_interface is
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
end sr_dsp_bus_interface;


architecture sr_dsp_businterface1 of sr_dsp_bus_interface is
begin
--	sr_bus: process(IOSTRB, RW, ADDRESS, ISQ, REG0, REG1, REG2, REG3, REG7, REG8, DATA)
--	sr_bus: process(IOSTRB, RW, ADDRESS, ISQ, REG0, REG1, REG3, REG7, REG8, DATA)
	sr_bus: process(IOSTRB, ISQ)
	begin
		if ISQ='0' and IOSTRB='0' then
				if RW='1' then
					-- DSP IO Read Cycle -- CPLD to DSP
					if    ADDRESS = x"0" then DATA <= REG0;
					elsif ADDRESS = x"1" then DATA <= REG1;
--					elsif ADDRESS = x"2" then DATA <= REG2;
					elsif ADDRESS = x"3" then DATA <= REG3;
					elsif ADDRESS = x"7" then DATA <= REG7;
					elsif ADDRESS = x"8" then DATA <= REG8;
					end if;
				elsif RW='0' then 
					-- DSP IO Write Cycle -- DSP to CPLD
					if     ADDRESS = x"4" then REG4 <= DATA;
					elsif  ADDRESS = x"5" then REG5 <= DATA;
					elsif  ADDRESS = x"6" then REG6 <= DATA;
					elsif  ADDRESS = x"9" then REG9 <= DATA;
					elsif  ADDRESS = x"a" then REGA <= DATA;
					end if;
				end if;
		else -- end of IO cycle, put all data lines offline "Tristate"
					DATA <= "ZZZZZZZZZZZZZZZZ"; -- reset DATA line to tristate at IOSTRB high, after 0ns min
		end if;
	end process;

end sr_dsp_businterface1;

