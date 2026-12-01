"""
fi_multi.sh helper: let the units of one benchmark share their large read-only tables (input
data, weights, expected results), so that a multi-campaign image with many builds still fits in
the FPGA's memory.

  python3 tools/share_ro.py <unit dir> <bench name> <object> [<object> ...]

Every read-only data object of at least 256 bytes defined in one of the objects is renamed
"<bench>__<object>__<symbol>", made global and weak. Units of the same benchmark then define it
under the same name, and the linker keeps one copy (the other copies' sections are dropped by
--gc-sections). A table is shared only if it holds no address (no relocation inside it), and the
script records a hash of its contents: fi_multi.sh refuses to link if two units define the same
shared table with different contents.
Writable variables are shared only when bench.conf lists them in SHARE_RW: they must be fully
rewritten by every run (e.g. multiply's result matrix "spmv.mul").
"""
import hashlib
import os
import subprocess
import sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

MIN_SIZE = 256


def candidates(path, share_rw=()):
    out = []
    with open(path, "rb") as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        relocated = {}
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                target = elf.get_section(sec["sh_info"])
                relocated.setdefault(target.name, []).extend(r["r_offset"] for r in sec.iter_relocations())
        for sym in symtab.iter_symbols():
            if sym["st_info"]["type"] != "STT_OBJECT":
                continue
            if sym.name in share_rw:              # writable, but rewritten by every run (bench.conf)
                out.append((sym.name, "rw"))
                continue
            if sym["st_size"] < MIN_SIZE:
                continue
            if sym["st_shndx"] in ("SHN_UNDEF", "SHN_ABS", "SHN_COMMON"):
                continue
            sec = elf.get_section(sym["st_shndx"])
            if not sec.name.startswith((".rodata", ".srodata")) or sec["sh_type"] == "SHT_NOBITS":
                continue
            lo, hi = sym["st_value"], sym["st_value"] + sym["st_size"]
            if any(lo <= o < hi for o in relocated.get(sec.name, [])):
                continue                                  # holds addresses: unit-specific
            data = sec.data()[lo:hi]
            out.append((sym.name, hashlib.sha1(data).hexdigest()))
    return out


def main():
    udir, bench, objs = sys.argv[1], sys.argv[2], sys.argv[3:]
    lines = []
    for obj in objs:
        base = os.path.splitext(os.path.basename(obj))[0].replace("-", "_")
        args = []
        for name, h in candidates(obj, os.environ.get("SHARE_RW", "").split()):
            new = f"{bench}__{base}__{name}".replace(".", "_")
            args += [f"--globalize-symbol={name}", f"--weaken-symbol={name}", f"--redefine-sym={name}={new}"]
            lines.append(f"{new} {h}")
        if args:   # three passes (older objcopy weakens only symbols that are already global):
                   # make the symbols global, then weak, then rename them
            for opt in ("--globalize-symbol", "--weaken-symbol", "--redefine-sym"):
                part = [x for x in args if x.startswith(opt)]
                subprocess.run(["riscv-none-elf-objcopy", *part, obj], check=True)
            nm = subprocess.run(["riscv-none-elf-nm", obj], capture_output=True, text=True, check=True).stdout
            kinds = {l.split()[-1]: l.split()[-2] for l in nm.splitlines() if len(l.split()) >= 2}
            bad = [n for n in (x.split("=")[-1] for x in args if x.startswith("--redefine-sym"))
                   if kinds.get(n) not in ("V", "W", "v", "w")]
            if bad:
                sys.exit(f"share_ro.py: {obj}: could not make {bad} weak (objcopy too old?)")
    with open(os.path.join(udir, "shared_ro.txt"), "w") as f:
        f.write("\n".join(lines) + ("\n" if lines else ""))


if __name__ == "__main__":
    main()
