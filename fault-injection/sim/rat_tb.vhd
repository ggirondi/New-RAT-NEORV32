-- Testbench for rat_soc: 1 MHz clock, prints every UART0 line as "UART: ...", and ends the
-- simulation when the program prints a line starting with PASS, FAIL or DONE.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.env.all;

entity rat_tb is
  generic (
    IMEM_SIZE : natural := 32*1024;
    DMEM_SIZE : natural := 8*1024;
    TRACE_EN  : boolean := false
  );
end entity;

architecture sim of rat_tb is
  constant f_clk_c : natural := 1_000_000;
  constant t_clk_c : time    := 1 sec / f_clk_c;
  constant t_bit_c : time    := 1 sec / 19200;
  signal clk  : std_ulogic := '0';
  signal rstn : std_ulogic := '0';
  signal txd  : std_ulogic;
begin

  clk  <= not clk after t_clk_c / 2;
  rstn <= '0', '1' after 20 * t_clk_c;

  dut: entity work.rat_soc
  generic map (CLOCK_FREQUENCY => f_clk_c, IMEM_SIZE => IMEM_SIZE, DMEM_SIZE => DMEM_SIZE,
               TRACE_EN => TRACE_EN)
  port map (clk_i => clk, rstn_i => rstn, uart0_txd_o => txd, uart0_rxd_i => '1');

  uart_monitor: process
    variable byte_v : std_ulogic_vector(7 downto 0);
    variable line_v : string(1 to 200);
    variable len_v  : natural := 0;
    variable code_v : natural;
  begin
    wait until rstn = '1';
    loop
      wait until falling_edge(txd);
      wait for t_bit_c * 1.5;
      for i in 0 to 7 loop
        byte_v(i) := txd;
        wait for t_bit_c;
      end loop;
      code_v := to_integer(unsigned(to_stdlogicvector(byte_v)));
      if code_v = 10 then
        report "UART: " & line_v(1 to len_v) severity note;
        if len_v >= 4 and (line_v(1 to 4) = "PASS" or line_v(1 to 4) = "FAIL" or line_v(1 to 4) = "DONE") then
          wait for 10 * t_clk_c;
          finish;
        end if;
        len_v := 0;
      elsif (code_v >= 32) and (code_v < 127) and (len_v < line_v'length) then
        len_v := len_v + 1;
        line_v(len_v) := character'val(code_v);
      end if;
    end loop;
  end process;

end architecture;
