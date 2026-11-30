/*
 * Timing and correctness run of one benchmark on NEORV32.
 * Output (parsed by sweep.py):
 *   BENCH <name>
 *   RESULT checksum <c> cycles <n> instructions <n>
 *   PASS            (output identical to the PC reference)   or   FAIL <k> values differ
 */
#include <neorv32.h>
#include "bench.h"

int main(void) {
  neorv32_rte_setup();
  rat_uart_init();
  neorv32_uart0_printf("BENCH %s\n", bench_name);

  bench_init();
  uint64_t c0 = neorv32_cpu_get_cycle(), i0 = neorv32_cpu_get_instret();
  bench_run();
  uint64_t c1 = neorv32_cpu_get_cycle(), i1 = neorv32_cpu_get_instret();

  int bad = bench_check();
  neorv32_uart0_printf("RESULT checksum %u cycles %u instructions %u\n",
                       bench_checksum(), (uint32_t)(c1 - c0), (uint32_t)(i1 - i0));
  if (bad) {
    neorv32_uart0_printf("FAIL %u values differ\n", (uint32_t)bad);
  } else {
    neorv32_uart0_puts("PASS\n");
  }
  return 0;
}
