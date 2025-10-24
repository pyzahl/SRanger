----------------------------------------------------------------------------------
-- Company: 
-- Engineer: 
-- 
-- Create Date:    14:40:04 02/24/2006 
-- Design Name: 
-- Module Name:    sr_parallel - Behavioral 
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

entity sr_parallel_in8_strb is
		Port (
			IO_STRB : in STD_LOGIC;
			PORT_IN8 : in STD_LOGIC_VECTOR (7 downto 0);
			DATA8 : out STD_LOGIC_VECTOR (7 downto 0)
		);
end sr_parallel_in8_strb;

architecture sr_parallel_in8_strb_1 of sr_parallel_in8_strb is
begin
	par_strb: process(IO_STRB, PORT_IN8)
		begin
			if IO_STRB='1' and IO_STRB'event then
				DATA8 <= PORT_IN8;
			end if;
		end process;
end sr_parallel_in8_strb_1;
