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

entity sr_parallel_in16 is
		Port (
			PORT_IN16 : in STD_LOGIC_VECTOR (15 downto 0);
			DATA16 : out STD_LOGIC_VECTOR (15 downto 0)
		);
end sr_parallel_in16;

entity sr_parallel_out16 is
		Port (
			PORT_OUT16 : out STD_LOGIC_VECTOR (15 downto 0);
			DATA16 : in STD_LOGIC_VECTOR (15 downto 0)
		);
end sr_parallel_out16;

architecture sr_parallel_in8_strb_1 of sr_parallel_in8_strb is
begin
	par_strb: process(IO_STRB)
		begin
			if IO_STRB='1' then
				DATA8 <= PORT_IN8;
			end if;
		end process;
end sr_parallel_in8_strb_1;

architecture sr_parallel_in16_1 of sr_parallel_in16 is
begin
	par_strb: process(PORT_IN16)
		begin
				DATA16 <= PORT_IN16;
		end process;
end sr_parallel_in16_1;

architecture sr_parallel_out16_1 of sr_parallel_out16 is
begin
	par_strb: process(DATA16)
		begin
				PORT_OUT16 <= DATA16;
		end process;
end sr_parallel_out16_1;

