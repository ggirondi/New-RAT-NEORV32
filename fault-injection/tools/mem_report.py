"""Memory use of every build in a sweep folder, from the files the sweep already keeps.

  python3 tools/mem_report.py results_lab/matrix1_least-used [more sweep folders ...]

For the reference and each pool<N>/ folder it reads kernel_rat.dis and main.elf and reports:
  kernel code   bytes of the critical function
  frame         stack frame of the critical function (bytes reserved by its prologue)
  stack ops     loads/stores relative to sp in the critical function (static count)
  .text/.data/.bss   size of the whole program
and the change of each against the reference. Writes mem.md and mem.csv into each folder.
No rebuild and no simulation is needed. Works for GCC and Clang builds (RISC-V objdump output).
"""
import csv
import os
import re
import shutil
import subprocess
import sys

LOADSTORE = ("lw", "sw", "lh", "sh", "lb", "sb", "lhu", "lbu", "c.lw", "c.sw", "c.lwsp", "c.swsp")


def func_body(dis_text, func):
    i = dis_text.index("<" + func + ">:")
    body = dis_text[i:]
    nxt = re.search(r"\n[0-9a-f]+ <(?!\.L)[^>]+>:", body[10:])
    return body[:nxt.start() + 10] if nxt else body


def kernel_mem(dis_file, func):
    """(code bytes, frame bytes, stack loads/stores) of func in an objdump -d listing."""
    code = frame = stack = 0
    for line in func_body(open(dis_file).read(), func).splitlines():
        parts = line.split("\t")
        if len(parts) < 3 or not re.match(r"\s*[0-9a-f]+:", parts[0]):
            continue
        code += len(parts[1].strip().replace(" ", "")) // 2        # bytes of the encoding
        op = parts[2].strip()
        ops = parts[3] if len(parts) > 3 else ""
        m = re.match(r"\s*sp,\s*sp,\s*(-\d+)", ops)
        if op in ("addi", "c.addi", "c.addi16sp") and m and frame == 0:
            frame = -int(m.group(1))                                  # first sp decrement = frame
        if op in LOADSTORE and ("(sp)" in ops or op.endswith("sp")):
            stack += 1
    return code, frame, stack


def elf_sizes(elf):
    """text, data, bss of a linked program (any GNU or LLVM size tool on the PATH)."""
    for tool in ("riscv-none-elf-size", "riscv32-unknown-elf-size", "llvm-size", "size"):
        if shutil.which(tool):
            out = subprocess.run([tool, elf], capture_output=True, text=True).stdout.splitlines()
            if len(out) >= 2:
                t, d, b = out[1].split()[:3]
                return int(t), int(d), int(b)
    return None


def builds(folder):
    yield "ref", os.path.join(folder, "reference")
    pools = [d for d in os.listdir(folder) if re.fullmatch(r"pool\d+", d)]
    for d in sorted(pools, key=lambda x: int(x[4:])):
        yield d[4:], os.path.join(folder, d)


def critical_function(folder):
    """KERNEL_FUNC from the sweep's title line, else from the benchmark's bench.conf."""
    md = os.path.join(folder, "sweep.md")
    if os.path.exists(md):
        m = re.search(r"critical function (\S+)", open(md).read())
        if m:
            return m.group(1)
    name = os.path.basename(os.path.normpath(folder)).split("_")[0]
    conf = os.path.join(os.path.dirname(__file__), "..", "bench", name, "bench.conf")
    for line in open(conf):
        if line.startswith("KERNEL_FUNC="):
            return line.split("=", 1)[1].strip().strip('"')
    sys.exit(f"cannot find the critical function for {folder}")


def report(folder):
    func = critical_function(folder)
    rows = []
    for pool, d in builds(folder):
        dis, elf = os.path.join(d, "kernel_rat.dis"), os.path.join(d, "main.elf")
        if not os.path.exists(dis):
            continue                                   # pool that did not compile
        code, frame, stack = kernel_mem(dis, func)
        sizes = elf_sizes(elf) if os.path.exists(elf) else None
        rows.append({"pool": pool, "kernel_code": code, "frame": frame, "stack_ops": stack,
                     "text": sizes and sizes[0], "data": sizes and sizes[1], "bss": sizes and sizes[2]})
    if not rows or rows[0]["pool"] != "ref":
        sys.exit(f"{folder}: no reference build")
    ref = rows[0]

    def d(r, k):
        if r[k] is None or ref[k] is None:
            return ""
        return f"{r[k] - ref[k]:+d}"

    with open(os.path.join(folder, "mem.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    lines = [f"# Memory use: {os.path.basename(os.path.normpath(folder))}, critical function {func}", "",
             "| Pool | Kernel code (B) | vs ref | Stack frame (B) | vs ref | Stack ops | Program .text (B) | vs ref | .data+.bss (B) |",
             "|---|---|---|---|---|---|---|---|---|"]
    for r in rows:
        db = "" if r["data"] is None else r["data"] + r["bss"]
        lines.append(f"| {r['pool']} | {r['kernel_code']} | {d(r, 'kernel_code')} | {r['frame']} | {d(r, 'frame')} | "
                     f"{r['stack_ops']} | {r['text'] or ''} | {d(r, 'text')} | {db} |")
    text = "\n".join(lines) + "\n"
    open(os.path.join(folder, "mem.md"), "w").write(text)
    print(text)


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    for folder in sys.argv[1:]:
        report(folder)
