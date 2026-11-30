/*
 * bench.c body for legacy benchmarks (see legacy_shim.h). The benchmark folder's bench.c is:
 *
 *     #include "legacy.h"          // LEGACY_NAME and LEGACY_EXPECTED
 *     #include "legacy_bench.inc"
 *
 * bench_check() passes when the captured output contains LEGACY_EXPECTED (the result part of
 * the golden output, e.g. "-413347274"). Leave LEGACY_EXPECTED empty ("") on a first run:
 * rat_main then prints the captured text (LEGACY_SHOW_OUTPUT), to be copied into legacy.h.
 */
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "bench.h"

#ifndef LEGACY_OUT_MAX
#define LEGACY_OUT_MAX 1024
#endif

int legacy_main(void);
void legacy_reset(void);        /* in kernel.c (see legacy_shim.h) */

const char *bench_name = LEGACY_NAME;
static char legacy_out[LEGACY_OUT_MAX];
static uint32_t legacy_len;

int bench_putchar(int c) {
  if (legacy_len < LEGACY_OUT_MAX - 1) {
    legacy_out[legacy_len++] = (char)c;
    legacy_out[legacy_len] = 0;
  }
  return c;
}

static void out_str(const char *s) {
  while (s && *s) bench_putchar(*s++);
}

static void out_num(uint32_t v, unsigned base, int upper, int neg, int width, char pad) {
  char tmp[12];
  int n = 0;
  do {
    unsigned d = v % base;
    tmp[n++] = (char)(d < 10 ? '0' + d : (upper ? 'A' : 'a') + d - 10);
    v /= base;
  } while (v);
  if (neg) tmp[n++] = '-';
  while (width-- > n) bench_putchar(pad);
  while (n) bench_putchar(tmp[--n]);
}

/* the common printf subset: %d %i %u %x %X %c %s %p %%, with l/ll and a width (0-padding) */
int bench_printf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  uint32_t start = legacy_len;
  for (; *fmt; fmt++) {
    if (*fmt != '%') { bench_putchar(*fmt); continue; }
    fmt++;
    char pad = ' ';
    int width = 0;
    if (*fmt == '0') { pad = '0'; fmt++; }
    while (*fmt >= '0' && *fmt <= '9') width = width * 10 + (*fmt++ - '0');
    while (*fmt == 'l' || *fmt == 'h') fmt++;
    switch (*fmt) {
      case 'd': case 'i': { int32_t v = va_arg(ap, int32_t);
                            out_num(v < 0 ? (uint32_t)(-v) : (uint32_t)v, 10, 0, v < 0, width, pad); break; }
      case 'u': out_num(va_arg(ap, uint32_t), 10, 0, 0, width, pad); break;
      case 'x': out_num(va_arg(ap, uint32_t), 16, 0, 0, width, pad); break;
      case 'X': out_num(va_arg(ap, uint32_t), 16, 1, 0, width, pad); break;
      case 'p': out_str("0x"); out_num(va_arg(ap, uint32_t), 16, 0, 0, 8, '0'); break;
      case 'c': bench_putchar(va_arg(ap, int)); break;
      case 's': out_str(va_arg(ap, const char *)); break;
      case '%': bench_putchar('%'); break;
      case 0:   fmt--; break;
      default:  bench_putchar('%'); bench_putchar(*fmt); break;
    }
  }
  va_end(ap);
  return (int)(legacy_len - start);
}

int bench_puts(const char *s) {
  out_str(s);
  bench_putchar('\n');
  return 1;
}

void bench_init(void) {
  legacy_reset();
  legacy_len = 0;
  memset(legacy_out, 0, sizeof(legacy_out));
}

void bench_run(void) {
  (void)legacy_main();
}

int bench_check(void) {
#ifdef LEGACY_SHOW_OUTPUT
  neorv32_uart0_printf("OUTPUT[%u]: %s\n", legacy_len, legacy_out);
#endif
  if (LEGACY_EXPECTED[0] == 0) {
    return 0;                         /* no expected text yet: first, exploratory run */
  }
  return strstr(legacy_out, LEGACY_EXPECTED) == 0;
}

uint32_t bench_checksum(void) {
  uint32_t s = 0x811C9DC5u;
  for (uint32_t k = 0; k < legacy_len; k++) s = (s ^ (uint8_t)legacy_out[k]) * 0x01000193u;
  return s;
}
