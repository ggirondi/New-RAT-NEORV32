multiply: a program from earlier NEORV32 fault-injection work, ported to the RAT flow.

What it does: 50x50 integer matrix product (x * ptr, both const in IMEM) followed by the sum of the result; prints "-413347274 Done_Done".
Source: original.c = multiply_main.c, unchanged.
Size: about 3.73 million cycles per run (1.04 million instructions); IMEM 32 KB, DMEM 16 KB (mul[50][50] alone is 10 KB).

The whole program is the RAT critical file (kernel.c includes it with main renamed legacy_main), so
the -ffixed flags restrict every one of its functions. tools/legacy_shim.h redirects printf into a
buffer and replaces the C library calls (malloc, free, snprintf, the string functions, clock) by
copies compiled inside kernel.c, so no instruction of the program runs without the RAT flags.
kernel_rat.dis shows no call to a library function; the only call out of the file is the final
printf, which writes into the buffer. tools/legacy_bench.inc compares the buffer with
LEGACY_EXPECTED (legacy.h) and calls legacy_reset() (kernel.c) before every run.

Check:   EXTRA=-DLEGACY_SHOW_OUTPUT tools/rat_build.sh bench/multiply $NV "" image
         then simulate: the line OUTPUT[n] shows the text and the run prints PASS.
Sweep and campaigns: as for the other benchmarks (tools/sweep.py, tools/fi_campaign.sh).
