dhrystone: a program from earlier NEORV32 fault-injection work, ported to the RAT flow.

What it does: Dhrystone 2.1 with DHRY_ITERS=100 (set in bench.conf); prints the final values "5,1,7,2,18,5,13,7,1 Done_Done".
Source: original.c = main.c of neorv32_vhds without its three GPIO writes (user mode cannot reach the peripherals); dhry_2.c and dhry.h unchanged. kernel.c compiles original.c and dhry_2.c as one file, so every Proc_/Func_ is restricted. The program's own strcmp and memcpy (NOSTRUCTASSIGN) are kept, the latter renamed dhry_memcpy.
Size: about 345,000 cycles per run with 100 iterations; IMEM 32 KB, DMEM 16 KB (Arr_2_Glob alone is 10 KB). The printed values do not depend on the iteration count, so a fault that only changes Arr_2_Glob is not seen as SDC.

The whole program is the RAT critical file (kernel.c includes it with main renamed legacy_main), so
the -ffixed flags restrict every one of its functions. tools/legacy_shim.h redirects printf into a
buffer and replaces the C library calls (malloc, free, snprintf, the string functions, clock) by
copies compiled inside kernel.c, so no instruction of the program runs without the RAT flags.
kernel_rat.dis shows no call to a library function; the only call out of the file is the final
printf, which writes into the buffer. tools/legacy_bench.inc compares the buffer with
LEGACY_EXPECTED (legacy.h) and calls legacy_reset() (kernel.c) before every run.

Check:   EXTRA=-DLEGACY_SHOW_OUTPUT tools/rat_build.sh bench/dhrystone $NV "" image
         then simulate: the line OUTPUT[n] shows the text and the run prints PASS.
Sweep and campaigns: as for the other benchmarks (tools/sweep.py, tools/fi_campaign.sh).
