-- NEORV32 system for the RAT experiments (NEORV32 1.13.0.x generic names).
-- CPU (RV32IM, counters) + IMEM + DMEM + UART0, plus the CLINT timer and the watchdog that the
-- fault injector needs, and the simulation-only instruction trace used for profiling.
-- Works as the design top for the board too (TRACE_EN must then stay false).
library ieee;
use ieee.std_logic_1164.all;

library neorv32;

entity rat_soc is
  generic (
    CLOCK_FREQUENCY : natural := 100_000_000;  -- Hz
    IMEM_SIZE       : natural := 32*1024;      -- bytes, must match the program's __neorv32_rom_size
    DMEM_SIZE       : natural := 8*1024;       -- bytes, must match the program's __neorv32_ram_size
    TRACE_EN        : boolean := false         -- write neorv32.tracer0.log (simulation only)
  );
  port (
    clk_i       : in  std_ulogic;
    rstn_i      : in  std_ulogic;              -- low-active
    uart0_txd_o : out std_ulogic;              -- 19200 baud, 8N1
    uart0_rxd_i : in  std_ulogic := '1'
  );
end entity;

architecture rtl of rat_soc is
begin

  neorv32_inst: entity neorv32.neorv32_top
  generic map (
    CLOCK_FREQUENCY     => CLOCK_FREQUENCY,
    BOOT_MODE_SELECT    => 2,         -- run the program stored in IMEM
    RISCV_ISA_M         => true,
    RISCV_ISA_U         => true,      -- user mode: the fault injector runs the kernel in it
    PMP_NUM_REGIONS     => 4,         -- memory protection: keeps the kernel out of the injector's memory
    PMP_TOR_MODE_EN     => true,
    RISCV_ISA_Zicntr    => true,
    CPU_FAST_MUL_EN     => true,
    IMEM_EN             => true,
    IMEM_SIZE           => IMEM_SIZE,
    DMEM_EN             => true,
    DMEM_SIZE           => DMEM_SIZE,
    IO_UART0_EN         => true,
    IO_CLINT_EN         => true,      -- machine timer: triggers the fault injection
    IO_WDT_EN           => true,      -- watchdog: recovers from hangs during injection
    IO_TRACER_EN        => TRACE_EN,
    IO_TRACER_SIMLOG_EN => TRACE_EN
  )
  port map (
    clk_i       => clk_i,
    rstn_i      => rstn_i,
    uart0_txd_o => uart0_txd_o,
    uart0_rxd_i => uart0_rxd_i
  );

end architecture;
