"""
RAT steps C and D for NEORV32: profile a simulation trace and choose a register pool.

Input
  - the instruction trace of the reference build (neorv32.tracer0.log, NEORV32 1.13.0.x;
    neorv32_trace0.log in newer versions)
  - main.elf of the same build (for function names)

Output
  1. Executed instructions per function -> the critical function (most executed)
  2. Reads and writes of every register x1..x31, whole run and inside the critical function
  3. A pool of N registers for the critical function, and the -ffixed-x flags that hide
     all the other registers from it

Pool order (--order)
  least-used  : registers least used over the whole run (dynamic count), the default
  args-first  : the unused argument registers first (a<k>..a7), then t0..t6, then s0..s11;
                the RISC-V counterpart of the low "initial" registers used in the RAT papers
Never in the flags: zero, sp, gp, tp, ra and the argument registers a0..a<k-1> (--args k).

Usage
  python3 profile_trace.py trace.log main.elf --function pathfinder_kernel --args 5 --pool 6
  python3 profile_trace.py trace.log main.elf --function pathfinder_kernel --args 5 --pool 6 --flags-only

Needs riscv-none-elf-nm on the PATH (or pass --nm). Also used as a module by sweep.py.
"""
import argparse
import bisect
import collections
import csv
import os
import re
import subprocess

ABI = ["zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "s0", "s1", "a0", "a1", "a2", "a3",
       "a4", "a5", "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11",
       "t3", "t4", "t5", "t6"]
FIXED_ROLE = {0: "hardwired zero", 2: "stack pointer", 3: "global pointer", 4: "thread pointer"}
# instructions without a destination register: every register operand is a read
NO_RD = re.compile(r"^(sb|sh|sw|beq|bne|blt|bge|bltu|bgeu|c\.sw|c\.swsp|c\.beqz|c\.bnez|c\.j|c\.jr|"
                   r"fence|fence\.i|ecall|ebreak|mret|wfi|c\.ebreak)$")
LINE = re.compile(r"^(\d+)\s+(\d+)\s+0x([0-9a-fA-F]{8})\s+0x[0-9a-fA-F]+\s+\S\s+(\S+)\s+(.*)$")
REG = re.compile(r"\bx(\d{1,2})\b")
T_REGS = [5, 6, 7, 28, 29, 30, 31]
S_REGS = [8, 9] + list(range(18, 28))


def never_reserve(nargs, keep_fp=False):
    nr = {1: "return address"}
    if keep_fp:
        nr[8] = "frame pointer (needed at -O0)"
    for k in range(min(nargs, 8)):
        nr[10 + k] = f"argument a{k}"
    return nr


def load_symbols(elf, nm):
    out = subprocess.run([nm, "-n", "--defined-only", elf], capture_output=True, text=True,
                         check=True).stdout
    syms = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "tTwW":
            syms.append((int(parts[0], 16), parts[2]))
    syms.sort()
    return [a for a, _ in syms], [n for _, n in syms]


def profile(trace, elf, crit=None, nm="riscv-none-elf-nm"):
    """Return per-function counts, the critical function and the register table."""
    addrs, names = load_symbols(elf, nm)
    per_func = collections.Counter()
    reads = {"all": collections.Counter(), "crit": collections.Counter()}
    writes = {"all": collections.Counter(), "crit": collections.Counter()}
    rows, total = [], 0
    cyc_first, cyc_last = {}, {}
    with open(trace, errors="ignore") as f:
        for line in f:
            m = LINE.match(line)
            if not m:
                continue
            pc = int(m.group(3), 16)
            i = bisect.bisect_right(addrs, pc) - 1
            fn = names[i] if i >= 0 else "?"
            per_func[fn] += 1
            total += 1
            cyc = int(m.group(2))
            cyc_first.setdefault(fn, cyc)
            cyc_last[fn] = cyc
            rows.append((fn, m.group(4), m.group(5)[:24]))   # fixed-width operand column
    crit = crit or per_func.most_common(1)[0][0]
    for fn, mnem, operands in rows:
        regs = [int(r) for r in REG.findall(operands)]
        if not regs:
            continue
        rd, rs = (None, regs) if NO_RD.match(mnem) else (regs[0], regs[1:])
        for scope in (("all", "crit") if fn == crit else ("all",)):
            if rd is not None:
                writes[scope][rd] += 1
            for r in rs:
                reads[scope][r] += 1
    table = [(x, ABI[x], reads["all"][x], writes["all"][x], reads["crit"][x], writes["crit"][x],
              FIXED_ROLE.get(x, "")) for x in range(32)]
    span = cyc_last.get(crit, 0) - cyc_first.get(crit, 0)
    return {"total": total, "per_func": per_func, "crit": crit, "table": table, "crit_span": span}


def profile_blocks(blocks, elf, crit=None, objdump="riscv-none-elf-objdump", nm="riscv-none-elf-nm"):
    """Same result as profile(), from the executed basic blocks of an emulator run
    (tools/uc_run.py): {(address, size): times executed}. Exact, and fast for long programs."""
    addrs, names = load_symbols(elf, nm)
    dis = subprocess.run([objdump, "-d", "-M", "numeric,no-aliases", elf], capture_output=True,
                         text=True, check=True).stdout
    ins = {}
    for line in dis.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$", line)
        if m:
            ins[int(m.group(1), 16)] = (m.group(3), m.group(4))
    execs = collections.Counter()
    for (a0, size), n in blocks.items():
        for pc in range(a0, a0 + size, 4):
            execs[pc] += n
    per_func = collections.Counter()
    reads = {"all": collections.Counter(), "crit": collections.Counter()}
    writes = {"all": collections.Counter(), "crit": collections.Counter()}
    fn_of = {}
    for pc, n in execs.items():
        i = bisect.bisect_right(addrs, pc) - 1
        fn = names[i] if i >= 0 else "?"
        fn_of[pc] = fn
        per_func[fn] += n
    total = sum(per_func.values())
    crit = crit or per_func.most_common(1)[0][0]
    for pc, n in execs.items():
        if pc not in ins:
            continue
        mnem, operands = ins[pc]
        regs = [int(r) for r in REG.findall(operands)]
        if not regs:
            continue
        rd, rs = (None, regs) if NO_RD.match(mnem) else (regs[0], regs[1:])
        for scope in (("all", "crit") if fn_of[pc] == crit else ("all",)):
            if rd is not None:
                writes[scope][rd] += n
            for r in rs:
                reads[scope][r] += n
    table = [(x, ABI[x], reads["all"][x], writes["all"][x], reads["crit"][x], writes["crit"][x],
              FIXED_ROLE.get(x, "")) for x in range(32)]
    return {"total": total, "per_func": per_func, "crit": crit, "table": table, "crit_span": 0}


def candidates(table, nargs, order="least-used", keep_fp=False):
    """Registers that may go in the pool, in the order they are added to it."""
    nr = never_reserve(nargs, keep_fp)
    cand = [t for t in table if t[0] not in FIXED_ROLE and t[0] not in nr]
    if order == "least-used":
        cand.sort(key=lambda t: (t[2] + t[3], t[0]))
    elif order == "args-first":
        rank = [x for x in range(10, 18) if x not in nr] + T_REGS + S_REGS
        cand.sort(key=lambda t: rank.index(t[0]))
    else:
        raise ValueError(order)
    return cand


def flags_for(table, nargs, pool_size, order="least-used", keep_fp=False):
    """(pool registers, -ffixed-x flag string) for a pool of pool_size registers."""
    cand = candidates(table, nargs, order, keep_fp)
    pool = cand[:pool_size]
    hidden = sorted(t[0] for t in cand[pool_size:])
    return [t[0] for t in pool], " ".join(f"-ffixed-x{x}" for x in hidden)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("trace")
    ap.add_argument("elf")
    ap.add_argument("--function", help="critical function (default: the most executed one)")
    ap.add_argument("--pool", type=int, default=6, help="number of registers in the pool")
    ap.add_argument("--args", type=int, default=2,
                    help="arguments of the critical function (a0.. are never reserved)")
    ap.add_argument("--order", choices=["least-used", "args-first"], default="least-used")
    ap.add_argument("--flags-only", action="store_true", help="print only the -ffixed-x flags")
    ap.add_argument("--keep-fp", action="store_true", help="never hide s0/fp (builds at -O0 need it)")
    ap.add_argument("--nm", default="riscv-none-elf-nm")
    a = ap.parse_args()

    p = profile(a.trace, a.elf, a.function, a.nm)
    pool, flags = flags_for(p["table"], a.args, a.pool, a.order, a.keep_fp)
    if a.flags_only:
        print(flags)
        return
    total, crit = p["total"], p["crit"]
    print(f"{total} instructions traced\n\nExecuted instructions per function")
    for fn, n in p["per_func"].most_common(8):
        print(f"  {fn:28s} {n:9d}  {100 * n / total:5.1f}%")
    print(f"\nCritical function: {crit}\n")
    print(f"{'reg':4s} {'ABI':5s} {'reads':>9s} {'writes':>9s} {'reads in crit.':>15s} "
          f"{'writes in crit.':>16s}  note")
    for x, abi, ra_, wa, rc, wc, note in p["table"]:
        print(f"x{x:<3d} {abi:5s} {ra_:9d} {wa:9d} {rc:15d} {wc:16d}  {note}")
    nr = never_reserve(a.args, a.keep_fp)
    print(f"\nPool of {a.pool} registers ({a.order}): " + ", ".join(f"x{x} ({ABI[x]})" for x in pool))
    print("\nCompiler flags hiding the other registers, for the critical file only:\n  " + flags)
    print("Always available (calling convention): " + ", ".join(f"x{x} ({n})" for x, n in nr.items()) +
          ", sp, gp, tp")
    out = os.path.splitext(a.trace)[0] + "_registers.csv"
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["reg", "abi", "reads", "writes", "reads_in_critical", "writes_in_critical", "note"])
        w.writerows(p["table"])
    print(f"\nRegister table written to {out}")


if __name__ == "__main__":
    main()
