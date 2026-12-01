"""
Pool-size sweep: how the cost of RAT changes with the number of registers left to the
critical function.

  python3 tools/sweep.py <bench dir> <NEORV32_HOME> [options]

Steps
  1. Build the reference (no restriction), simulate it with the instruction trace, profile it.
  2. For every pool size N: hide all other registers with -ffixed-x, build, simulate, record.
  3. Write results/<bench>_<order>.csv and .md, and keep each build's disassembly.

Options
  --pools 0,1,2,4,6,8   pool sizes to try (default 0..12)
  --order least-used | args-first     how registers are added to the pool (see profile_trace.py)
  --build-only          build every image but do not simulate (for Vivado: each image is kept
                        in results/<bench>_<order>/pool<N>/neorv32_imem_image.vhd)
  --extra "-DUART_SETUP_4ARGS"        extra flags for the whole program (NEORV32 >= 1.13.1)
  --cc clang --opt=-O0                compiler and optimisation level of the critical file
  --style fastx         use the RAT authors' allocator instead of -ffixed-x (needs their clang:
                        --cc ~/rat_orig/build/bin/clang --opt=-Os --style fastx), on KERNEL_FUNC only
  --style fastx-file    the same allocator on every function of the critical file (-allFuncsf):
                        the same scope as -ffixed-x, for a GCC / Clang comparison
  --args N              argument registers never forbidden (default KERNEL_ARGS); clang refuses
                        -ffixed on argument registers that calls inside the critical file need

  --emulator            run the programs in the Unicorn CPU emulator (tools/uc_run.py) instead of
                        GHDL: for long benchmarks (cifar10). Exact instruction counts, profile and
                        PASS/FAIL, but no cycle counts (pip install unicorn pyelftools)

Needs GHDL (sudo apt install ghdl) for the simulations, or Unicorn with --emulator.
"""
import argparse
import csv
import os
import re
import shutil
import signal
import subprocess
import sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
sys.path.insert(0, TOOLS)
import profile_trace as pt  # noqa: E402

DIS_REG = re.compile(r"\b(zero|ra|sp|gp|tp|t[0-6]|s1[01]|s[0-9]|a[0-7]|fp)\b")


class Timeout:
    returncode = -9
    stdout = stderr = "timeout"


def run(cmd, env=None, timeout=None):
    """Run a command; on timeout kill it with all its children (GHDL, cc1) and return Timeout."""
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=env,
                         start_new_session=True)
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.communicate()
        return Timeout()
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def conf(bench):
    c = {}
    for line in open(os.path.join(bench, "bench.conf")):
        m = re.match(r"^(\w+)=\"?([^\"#]*)\"?", line.strip())
        if m:
            c[m.group(1)] = m.group(2).strip()
    return c


def static_info(dis_file, func):
    """Registers used by func and its stack loads/stores, from the disassembly."""
    txt = open(dis_file).read()
    i = txt.index("<" + func + ">:")
    body = txt[i:]
    nxt = re.search(r"\n[0-9a-f]+ <(?!\.L)[^>]+>:", body[10:])
    body = body[:nxt.start() + 10] if nxt else body
    used, n, stack = set(), 0, 0
    for line in body.splitlines():
        parts = line.split("\t")
        if len(parts) < 4:
            continue
        n += 1
        ops = parts[3] if len(parts) > 3 else ""
        for r in DIS_REG.findall(ops):
            used.add("s0" if r == "fp" else r)
        if parts[2].strip() in ("lw", "sw", "lh", "sh", "lb", "sb", "lhu", "lbu") and "(sp)" in ops:
            stack += 1
    used.discard("zero")
    order = pt.ABI
    return n, sorted(used, key=order.index), stack


def build(bench, nv, flags, a, target="image"):
    env = dict(os.environ, CC=a.cc, OPT=a.opt, EXTRA=a.extra)
    r = run([os.path.join(TOOLS, "rat_build.sh"), bench, nv, flags, target], env, timeout=a.build_timeout)
    if isinstance(r, Timeout):
        return "build_timeout", "compiler did not finish"
    if r.returncode == 3:
        return "compile_fail", r.stdout.strip()
    if r.returncode != 0:
        sys.exit(f"build failed:\n{r.stdout}\n{r.stderr}")
    return "ok", r.stdout


def simulate(bench, nv, work, c, trace=False, timeout=None):
    cmd = [os.path.join(ROOT, "sim", "ghdl_sim.sh"), nv, os.path.join(bench, "neorv32_imem_image.vhd"),
           work, "--imem", str(int(c.get("IMEM_KB", 32)) * 1024), "--dmem", str(int(c.get("DMEM_KB", 8)) * 1024)]
    if trace:
        cmd.append("--trace")
    r = run(cmd, timeout=timeout)
    if isinstance(r, Timeout):
        return "timeout", ""
    out = r.stdout
    m = re.search(r"RESULT checksum (\d+) cycles (\d+) instructions (\d+)", out)
    ok = "UART: PASS" in out
    if not m:
        return None, out
    return {"checksum": int(m.group(1)), "cycles": int(m.group(2)), "instructions": int(m.group(3)),
            "pass": ok}, out


def emulate(bench, blocks=False):
    import uc_run
    r = uc_run.run(os.path.join(bench, "main.elf"), blocks=blocks, quiet=True)
    if r["checksum"] is None:
        return None, "\n".join(r["lines"]), None
    return {"checksum": r["checksum"], "cycles": None, "instructions": r["instructions"],
            "pass": r["pass"]}, "\n".join(r["lines"]), r["blocks"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("bench")
    ap.add_argument("neorv32_home")
    ap.add_argument("--pools", default=",".join(str(i) for i in range(13)))
    ap.add_argument("--order", choices=["least-used", "args-first"], default="least-used")
    ap.add_argument("--build-only", action="store_true")
    ap.add_argument("--extra", default="")
    ap.add_argument("--cc", default="riscv-none-elf-gcc")
    ap.add_argument("--args", type=int, default=None,
                    help="argument registers never forbidden (default: KERNEL_ARGS of bench.conf); "
                         "clang refuses -ffixed on argument registers that calls inside the file need")
    ap.add_argument("--style", choices=["ffixed", "fastx", "fastx-file"], default="ffixed",
                    help="ffixed: hide registers with -ffixed-x; fastx: the authors' -regalloc=fastX pool")
    ap.add_argument("--opt", default="-Os")
    ap.add_argument("--results", default=os.path.join(ROOT, "results"))
    ap.add_argument("--build-timeout", type=int, default=300, help="seconds per build (default 300)")
    ap.add_argument("--sim-timeout", type=int, default=1800, help="seconds per simulation (default 1800)")
    ap.add_argument("--emulator", action="store_true", help="Unicorn instead of GHDL (no cycle counts)")
    a = ap.parse_args()

    bench = os.path.abspath(a.bench)
    nv = os.path.abspath(a.neorv32_home)
    c = conf(bench)
    func, nargs = c["KERNEL_FUNC"], int(c.get("KERNEL_ARGS", 0))
    if a.args is not None:
        nargs = a.args
    name = os.path.basename(bench.rstrip("/"))
    tag = f"{name}_{a.order}" + ("" if a.cc == "riscv-none-elf-gcc" and a.opt == "-Os"
                                 else f"_{os.path.basename(a.cc)}{a.opt}") + \
          {"ffixed": "", "fastx": "_fastX", "fastx-file": "_fastXfile"}[a.style] + \
          ("" if a.args is None else f"_args{a.args}")
    outdir = os.path.join(a.results, tag)
    os.makedirs(outdir, exist_ok=True)
    work = os.path.join(outdir, "sim_work")

    # 1. reference build, traced simulation, profile
    print(f"[{name}] reference build", flush=True)
    st, msg = build(bench, nv, "", a)
    if st != "ok":
        err = os.path.join(bench, "kernel_rat.err")
        detail = open(err).read() if os.path.exists(err) else ""
        sys.exit(f"reference build failed ({st}): {msg}\n{detail}")
    ref_n, ref_regs, ref_stack = static_info(os.path.join(bench, "kernel_rat.dis"), func)
    refdir = os.path.join(outdir, "reference")
    os.makedirs(refdir, exist_ok=True)
    for f in ("main.elf", "neorv32_imem_image.vhd", "kernel_rat.dis"):
        shutil.copy(os.path.join(bench, f), refdir)
    trace = None
    if a.emulator and not a.build_only:
        print(f"[{name}] reference run in the emulator", flush=True)
        ref, log, blocks = emulate(bench, blocks=True)
        if not ref or not ref["pass"]:
            sys.exit("reference run did not PASS:\n" + log)
        prof = pt.profile_blocks(blocks, os.path.join(refdir, "main.elf"), func)
    elif not a.build_only:
        print(f"[{name}] reference simulation with trace", flush=True)
        ref, log = simulate(bench, nv, work, c, trace=True, timeout=a.sim_timeout)
        if ref == "timeout" or not ref or not ref["pass"]:
            sys.exit("reference run did not PASS:\n" + log)
        trace = os.path.join(refdir, "neorv32.tracer0.log")
        shutil.move(os.path.join(work, "neorv32.tracer0.log"), trace)
    else:
        trace = os.path.join(refdir, "neorv32.tracer0.log")
        if not os.path.exists(trace):
            sys.exit(f"--build-only needs the reference trace at {trace} (simulate the reference "
                     f"image once in Vivado with the tracer on and copy the log there)")
        ref = None
    if not (a.emulator and not a.build_only):
        prof = pt.profile(trace, os.path.join(refdir, "main.elf"), func)
    share = 100 * prof["per_func"][func] / prof["total"]
    keep_fp = "O0" in a.opt          # at -O0 the frame pointer s0 is required
    cand = pt.candidates(prof["table"], nargs, a.order, keep_fp)
    print(f"[{name}] {func}: {share:.1f}% of executed instructions; pool order: "
          + " ".join(pt.ABI[t[0]] for t in cand), flush=True)

    rows = [{"pool": "ref", "pool_regs": "all", "status": "ok", "kernel_instr_static": ref_n,
             "regs_used": len(ref_regs), "stack_ops_static": ref_stack,
             "cycles": ref and ref["cycles"], "instructions": ref and ref["instructions"],
             "pass": ref and ref["pass"], "regs_list": " ".join(ref_regs)}]

    for n in [int(x) for x in a.pools.split(",")]:
        if n > len(cand):
            continue
        pool, flags = pt.flags_for(prof["table"], nargs, n, a.order, keep_fp)
        if a.style in ("fastx", "fastx-file"):
            if n == 0:
                continue
            scope = f"-mllvm -funcListf={func}" if a.style == "fastx" else "-mllvm -allFuncsf"
            flags = (f"-mllvm -regalloc=fastX {scope} "
                     f"-mllvm -regPoolGPf={','.join(f'X{x}' for x in pool)}")
        names = " ".join(pt.ABI[x] for x in pool) or "-"
        st, msg = build(bench, nv, flags, a)
        row = {"pool": n, "pool_regs": names, "status": st}
        if st != "ok":
            why = "build timed out" if st == "build_timeout" else "does not compile"
            print(f"[{name}] pool {n:2d} ({names}): {why}", flush=True)
            rows.append(row)
            continue
        kn, regs, stack = static_info(os.path.join(bench, "kernel_rat.dis"), func)
        pdir = os.path.join(outdir, f"pool{n}")
        os.makedirs(pdir, exist_ok=True)
        for f in ("main.elf", "neorv32_imem_image.vhd", "kernel_rat.dis"):
            shutil.copy(os.path.join(bench, f), pdir)
        with open(os.path.join(pdir, "flags.txt"), "w") as f:
            f.write(flags + "\n")
        row.update(kernel_instr_static=kn, regs_used=len(regs), stack_ops_static=stack,
                   regs_list=" ".join(regs))
        if not a.build_only:
            if a.emulator:
                r, log, _ = emulate(bench)
            else:
                r, log = simulate(bench, nv, work, c, timeout=a.sim_timeout)
            if os.path.exists(os.path.join(work, "sim.log")):
                shutil.copy(os.path.join(work, "sim.log"), pdir)      # keep what the program printed
            if r == "timeout":
                row["status"] = "sim_timeout"
            elif not r:
                row["status"] = "no_output"
            else:
                row.update(cycles=r["cycles"], instructions=r["instructions"], pass_=r["pass"])
                row["pass"] = r["pass"]
                row.pop("pass_", None)
        rows.append(row)
        if row["status"] != "ok":
            print(f"[{name}] pool {n:2d} ({names}): {len(regs)} registers used, simulation "
                  f"{'timed out' if row['status'] == 'sim_timeout' else 'gave no result'}", flush=True)
            continue
        cyc = row.get("cycles")
        ins = row.get("instructions")
        extra = "" if cyc is None or ref is None else \
            f", {cyc} cycles ({100 * (cyc / ref['cycles'] - 1):+.1f}%), {'PASS' if row['pass'] else 'FAIL'}"
        if cyc is None and ins and ref:
            extra = f", {ins} instructions ({100 * (ins / ref['instructions'] - 1):+.1f}%), " \
                    f"{'PASS' if row['pass'] else 'FAIL'}"
        print(f"[{name}] pool {n:2d} ({names}): {len(regs)} registers used, {stack} stack ops{extra}",
              flush=True)

    keys = ["pool", "pool_regs", "status", "regs_used", "kernel_instr_static", "stack_ops_static",
            "cycles", "instructions", "pass", "regs_list"]
    with open(os.path.join(outdir, "sweep.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, keys)
        w.writeheader()
        for r in rows:
            w.writerow({k: r.get(k, "") for k in keys})
    with open(os.path.join(outdir, "sweep.md"), "w") as f:
        f.write(f"# Pool-size sweep: {name}, critical function {func} ({share:.1f}% of instructions)\n\n")
        f.write(f"Pool order: {a.order}; compiler {a.cc} {a.opt}\n\n")
        f.write("| Pool | Pool registers | Registers used | Stack ops (static) | Cycles | vs ref | Instructions | Result |\n")
        f.write("|---|---|---|---|---|---|---|---|\n")
        rc = ref and ref["cycles"]
        for r in rows:
            if r["status"] != "ok":
                label = {"compile_fail": "does not compile", "build_timeout": "build timed out",
                         "sim_timeout": "simulation timed out", "no_output": "no result"}.get(r["status"], r["status"])
                f.write(f"| {r['pool']} | {r['pool_regs']} | {r.get('regs_used', '')} | {r.get('stack_ops_static', '')} | {label} | | | |\n")
                continue
            cyc = r.get("cycles")
            d = f"{100 * (cyc / rc - 1):+.1f}%" if cyc and rc else ""
            ri, ins = ref and ref["instructions"], r.get("instructions")
            if not cyc and ins and ri:
                d = f"{100 * (ins / ri - 1):+.1f}% (instr.)"
            res = "" if r.get("pass") in (None, "") else ("PASS" if r["pass"] else "FAIL")
            f.write(f"| {r['pool']} | {r['pool_regs']} | {r['regs_used']} | {r['stack_ops_static']} | "
                    f"{cyc or ''} | {d} | {r.get('instructions') or ''} | {res} |\n")
    shutil.rmtree(work, ignore_errors=True)
    print(f"[{name}] results in {outdir}/sweep.md and sweep.csv")


if __name__ == "__main__":
    main()
