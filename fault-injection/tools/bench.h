/*
 * Interface every RAT benchmark implements (in its bench.c).
 * The same benchmark is then run by rat_main.c (timing and correctness) and by
 * fi_main.c (fault injection).
 */
#ifndef RAT_BENCH_H
#define RAT_BENCH_H
#include <stdint.h>

extern const char *bench_name;
void     bench_init(void);      /* restore inputs and clear outputs before every run */
void     bench_run(void);       /* the measured part: calls the critical function    */
int      bench_check(void);     /* number of output values that differ from the PC   */
uint32_t bench_checksum(void);  /* checksum of the output                             */

/* UART setup: NEORV32 1.13.0.x takes 3 arguments, 1.13.1 and newer take 4 */
#include <neorv32.h>
static inline void rat_uart_init(void) {
#ifdef UART_SETUP_4ARGS
  neorv32_uart_setup(NEORV32_UART0, 19200, 0, 0);
#else
  neorv32_uart_setup(NEORV32_UART0, 19200, 0);
#endif
}
#endif
