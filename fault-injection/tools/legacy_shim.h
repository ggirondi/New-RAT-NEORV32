/*
 * Shim for "legacy" benchmarks: stand-alone NEORV32 programs that print their result over the
 * UART and end with "Done_Done" (dhrystone, dijkstra, multiply, ...).
 *
 * The benchmark's original source is included unchanged in kernel.c, with its main() renamed to
 * legacy_main(). This header is included first and redirects every UART print into a buffer, so
 * the program can run as the RAT critical code (also in user mode under the fault injector) and
 * its printed text can be compared with the expected output.
 */
#ifndef LEGACY_SHIM_H
#define LEGACY_SHIM_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <neorv32.h>     /* included first: the redirections below do not touch its declarations */

int  bench_printf(const char *fmt, ...);
int  bench_puts(const char *s);
int  bench_putchar(int c);

#undef printf
#undef puts
#undef putchar
#define printf  bench_printf
#define puts    bench_puts
#define putchar bench_putchar

/* NEORV32 UART calls of the original program */
#undef neorv32_uart0_printf
#undef neorv32_uart0_puts
#undef neorv32_uart0_putc
#undef neorv32_uart0_setup
#define neorv32_uart0_printf(...)     bench_printf(__VA_ARGS__)
#define neorv32_uart0_puts(s)         ((void)bench_printf("%s", (s)))
#define neorv32_uart0_putc(c)         ((void)bench_putchar(c))
#define neorv32_uart0_setup(...)      ((void)0)
#define neorv32_uart_printf(u, ...)   bench_printf(__VA_ARGS__)
#define neorv32_uart_puts(u, s)       ((void)bench_printf("%s", (s)))
#define neorv32_uart_putc(u, c)       ((void)bench_putchar(c))
#define neorv32_uart_setup(...)       ((void)0)
#define neorv32_rte_setup()           ((void)0)

/* ---- C library replacements, compiled inside the critical file ----
 * The kernel runs in user mode: newlib's malloc (no heap in the RAT build), snprintf (large,
 * reentrancy state) and clock() (reads mcycle, a machine-mode CSR) cannot be used there. The
 * string functions are replaced too, so that every instruction the program executes is
 * compiled with the RAT flags (libc is compiled without them). Build the critical file with
 * -fno-builtin -fno-tree-loop-distribute-patterns so GCC does not turn these loops back into
 * library calls; kernel_rat.dis must show no call to a libc function. */
#include <stddef.h>
#include <stdarg.h>

#ifndef LEGACY_HEAP
#define LEGACY_HEAP 2048                 /* bytes; reset by legacy_reset() before every run */
#endif
static uint32_t legacy_heap[LEGACY_HEAP / 4];
static uint32_t legacy_heap_top;         /* in words */
static uint32_t *legacy_free_list;       /* freed blocks: word 0 = size in words, word 1 = next */

static void legacy_heap_reset(void) { legacy_heap_top = 0; legacy_free_list = 0; }

static void *bench_malloc(size_t n) {
  uint32_t w = (uint32_t)((n + 3) / 4);
  if (w < 1) w = 1;
  uint32_t **pp = &legacy_free_list;     /* reuse a freed block of the same size */
  while (*pp) {
    uint32_t *b = *pp;
    if (b[0] == w) { *pp = (uint32_t *)b[1]; return b + 1; }
    pp = (uint32_t **)&b[1];
  }
  if (legacy_heap_top + w + 1 > LEGACY_HEAP / 4) return 0;
  uint32_t *b = &legacy_heap[legacy_heap_top];
  b[0] = w;
  legacy_heap_top += w + 1;
  return b + 1;
}

static void bench_free(void *p) {
  if (!p) return;
  uint32_t *b = (uint32_t *)p - 1;
  b[1] = (uint32_t)legacy_free_list;
  legacy_free_list = b;
}

static size_t bench_strlen(const char *s) { size_t n = 0; while (s[n]) n++; return n; }
static char *bench_strcpy(char *d, const char *s) { char *r = d; while ((*d++ = *s++)) ; return r; }
static int bench_strcmp(const char *a, const char *b) {
  while (*a && *a == *b) { a++; b++; }
  return (unsigned char)*a - (unsigned char)*b;
}
static char *bench_strncat(char *d, const char *s, size_t n) {
  char *r = d;
  while (*d) d++;
  while (n-- && *s) *d++ = *s++;
  *d = 0;
  return r;
}
static void *bench_memcpy(void *d, const void *s, size_t n) {
  char *dd = (char *)d; const char *ss = (const char *)s;
  while (n--) *dd++ = *ss++;
  return d;
}
static void *bench_memset(void *d, int c, size_t n) {
  char *dd = (char *)d;
  while (n--) *dd++ = (char)c;
  return d;
}

/* snprintf subset: %d %i %u %x %c %s %%, no width */
static int bench_snprintf(char *buf, size_t size, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  size_t o = 0;
#define LEGACY_PUT(ch) do { if (o + 1 < size) buf[o] = (ch); o++; } while (0)
  for (; *fmt; fmt++) {
    if (*fmt != '%') { LEGACY_PUT(*fmt); continue; }
    fmt++;
    if (*fmt == 'd' || *fmt == 'i' || *fmt == 'u' || *fmt == 'x') {
      char c = *fmt;
      uint32_t v = va_arg(ap, uint32_t);
      if ((c == 'd' || c == 'i') && (int32_t)v < 0) { LEGACY_PUT('-'); v = (uint32_t)(-(int32_t)v); }
      unsigned base = (c == 'x') ? 16 : 10;
      char tmp[12]; int k = 0;
      do { unsigned d = v % base; tmp[k++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); v /= base; } while (v);
      while (k) LEGACY_PUT(tmp[--k]);
    } else if (*fmt == 's') {
      const char *s = va_arg(ap, const char *);
      while (s && *s) LEGACY_PUT(*s++);
    } else if (*fmt == 'c') {
      LEGACY_PUT((char)va_arg(ap, int));
    } else if (*fmt == 0) {
      break;
    } else {
      LEGACY_PUT(*fmt);
    }
  }
#undef LEGACY_PUT
  if (size) buf[o < size ? o : size - 1] = 0;
  va_end(ap);
  return (int)o;
}

static unsigned long bench_clock(void) { return 0; }   /* timing is measured by the harness */

#define malloc   bench_malloc
#define free     bench_free
#define strlen   bench_strlen
#define strcpy   bench_strcpy
#define strcmp   bench_strcmp
#define strncat  bench_strncat
#define memcpy   bench_memcpy
#define memset   bench_memset
#define snprintf bench_snprintf
#define clock    bench_clock

/* kernel.c defines legacy_reset(): called by bench_init() before every run, it resets the
   heap and any global state the program expects to find at its start-up value */
void legacy_reset(void);

#endif
