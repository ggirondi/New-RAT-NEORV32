/* Second matrix-multiplication benchmark (the "multiply" program of neorv32_vhds), legacy port.
   Golden result, verified in GHDL (v13 flow): -413347274 Done_Done */
#define LEGACY_NAME     "multiply"
#define LEGACY_EXPECTED "-413347274 Done_Done"
#define LEGACY_OUT_MAX  64     /* the program prints about 20 characters; small, so 4 builds fit in 16 KB DMEM */
