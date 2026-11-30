"""
Run a NEORV32 program image (main.elf from rat_build.sh, the timing program) in the Unicorn
CPU emulator, for long benchmarks that GHDL simulates too slowly: prints the UART output and
the number of instructions executed. Unicorn does not model NEORV32 timing, so the cycle count
the program prints is meaningless here; use instructions x the CPI measured in GHDL or on the
board.

  pip install unicorn pyelftools
  python3 tools/uc_run.py bench/cifar10/main.elf [--max-instr N]
"""
import argparse
import sys

from elftools.elf.elffile import ELFFile
from unicorn import Uc, UcError, UC_ARCH_RISCV, UC_MODE_RISCV32, UC_HOOK_BLOCK, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ
from unicorn.riscv_const import UC_RISCV_REG_PC

UART0_CTRL = 0xFFF50000          # NEORV32 1.13: UART0 control register
UART0_DATA = 0xFFF50004          # data register
TX_NFULL = 1 << 19               # 'TX FIFO not full': always ready here


def run(elf_path, max_instr=2_000_000_000, blocks=False, quiet=False):
    """Run the program; return {"lines": [...], "instructions": n, "pass": bool,
    "checksum": int or None, "blocks": Counter of (address, size) if blocks=True}."""
    import collections
    uc = Uc(UC_ARCH_RISCV, UC_MODE_RISCV32)
    uc.mem_map(0x00000000, 1 << 20)            # IMEM
    uc.mem_map(0x80000000, 1 << 20)            # DMEM
    uc.mem_map(0xFFE00000, 0x00200000)         # peripherals as plain memory
    with open(elf_path, "rb") as f:
        elf = ELFFile(f)
        entry = elf.header.e_entry
        for seg in elf.iter_segments():
            if seg["p_type"] == "PT_LOAD" and seg["p_filesz"]:
                uc.mem_write(seg["p_paddr"], seg.data())
    out, lines = [], []
    count = [0]
    bc = collections.Counter()

    def on_write(uc_, access, addr, size, value, user):
        ch = chr(value & 0xFF)
        out.append(ch)
        if ch == "\n":
            line = "".join(out).rstrip()
            out.clear()
            lines.append(line)
            if not quiet:
                print("UART:", line, flush=True)
            if line in ("PASS", "FAIL") or line.startswith("DONE"):
                uc_.emu_stop()

    def on_ctrl_read(uc_, access, addr, size, value, user):
        v = int.from_bytes(uc_.mem_read(UART0_CTRL, 4), "little") | TX_NFULL
        uc_.mem_write(UART0_CTRL, v.to_bytes(4, "little"))

    def on_block(uc_, addr, size, user):
        count[0] += size // 4
        if blocks:
            bc[(addr, size)] += 1
        if count[0] > max_instr:
            uc_.emu_stop()

    uc.hook_add(UC_HOOK_MEM_WRITE, on_write, begin=UART0_DATA, end=UART0_DATA)
    uc.hook_add(UC_HOOK_MEM_READ, on_ctrl_read, begin=UART0_CTRL, end=UART0_CTRL)
    uc.hook_add(UC_HOOK_BLOCK, on_block)
    try:
        uc.emu_start(entry, 0xFFFFFFFF)
    except UcError as e:
        lines.append(f"stopped: {e} at pc {uc.reg_read(UC_RISCV_REG_PC):#x}")
    import re
    m = next((re.search(r"RESULT checksum (\d+)", l) for l in lines if "RESULT" in l), None)
    return {"lines": lines, "instructions": count[0], "pass": "PASS" in lines,
            "checksum": int(m.group(1)) if m else None, "blocks": bc}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("--max-instr", type=int, default=2_000_000_000)
    a = ap.parse_args()
    r = run(a.elf, a.max_instr)
    for l in r["lines"]:
        if l.startswith("stopped"):
            print(l)
    print(f"instructions: {r['instructions']}")


if __name__ == "__main__":
    main()
