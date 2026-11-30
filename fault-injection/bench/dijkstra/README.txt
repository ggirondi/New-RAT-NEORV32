dijkstra: a program from earlier NEORV32 fault-injection work, ported to the RAT flow.

What it does: MiBench-style Dijkstra on a 7-node adjacency matrix: 7 shortest paths, collected in a string; prints "12: 0 3|53: 1 6 4|...|41: 6 2 Done_Done".
Source: original.c = dijkstra_main.c, unchanged. malloc/free/snprintf/strncat/strlen come from tools/legacy_shim.h (a small heap reset before every run); kernel.c also empties the queue (qHead, g_qCount) before every run.
Size: about 163,000 cycles per run; IMEM 32 KB, DMEM 8 KB.

The whole program is the RAT critical file (kernel.c includes it with main renamed legacy_main), so
the -ffixed flags restrict every one of its functions. tools/legacy_shim.h redirects printf into a
buffer and replaces the C library calls (malloc, free, snprintf, the string functions, clock) by
copies compiled inside kernel.c, so no instruction of the program runs without the RAT flags.
kernel_rat.dis shows no call to a library function; the only call out of the file is the final
printf, which writes into the buffer. tools/legacy_bench.inc compares the buffer with
LEGACY_EXPECTED (legacy.h) and calls legacy_reset() (kernel.c) before every run.

Check:   EXTRA=-DLEGACY_SHOW_OUTPUT tools/rat_build.sh bench/dijkstra $NV "" image
         then simulate: the line OUTPUT[n] shows the text and the run prints PASS.
Sweep and campaigns: as for the other benchmarks (tools/sweep.py, tools/fi_campaign.sh).
