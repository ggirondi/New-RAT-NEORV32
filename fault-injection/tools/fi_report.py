"""
Summarise fault-injection campaigns written by fi_main.c (simulation log or UART capture).

  python3 tools/fi_report.py fi.log                    one campaign
  python3 tools/fi_report.py ref/fi.log rat/fi.log     reference vs RAT build (same seed and runs)

Per campaign: runs per class, failure rate, the 95% error margin, and failures per injected
register. Classes:
  MASKED   output correct (detail: VANISH = state identical, ONA = state differs)
  SDC      silent data corruption: finished with a wrong output (detail: OMM)
  TIMEOUT  did not finish within 3x the fault-free time (detail: HANG, or UT = stopped on an
           exception; on bare metal an exception means the program never completes)
Logs with the older five-class lines are converted with the same mapping. With two campaigns also: the MWTF ratio and how the same faults
(run i = same register, bit and relative time in both builds) changed class.

MWTF (mean work to failure) is proportional to 1 / (failure rate x execution time), so
  MWTF_rat / MWTF_ref = (failure_rate_ref x cycles_ref) / (failure_rate_rat x cycles_rat).
Failures = SDC + TIMEOUT.
"""
import collections
import math
import os
import re
import sys

CLASSES = ["MASKED", "SDC", "TIMEOUT"]
DETAILS = ["VANISH", "ONA", "OMM", "UT", "HANG"]
TO_MAIN = {"VANISH": "MASKED", "ONA": "MASKED", "OMM": "SDC", "UT": "TIMEOUT", "HANG": "TIMEOUT",
           "NOINJ": "NOINJ"}
FAIL = {"SDC", "TIMEOUT"}
ABI = ["zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "s0", "s1", "a0", "a1", "a2", "a3", "a4",
       "a5", "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11", "t3", "t4",
       "t5", "t6"]
RUN = re.compile(r"FI (\d+) x(\d+) (\d+) (\d+) (\w+)(?: (\w+))?")
HEAD = re.compile(r"FIBENCH (\S+) cycles (\d+) runs (\d+) seed (\d+)")


def load(path):
    c = {"path": path, "runs": {}, "bench": "?", "cycles": 0, "hidden": set(), "dups": set(),
         "total": 0, "start": None}
    for line in open(path, errors="ignore"):
        m = HEAD.search(line)
        if m:
            c["bench"], c["cycles"], c["total"] = m.group(1), int(m.group(2)), int(m.group(3))
        m = RUN.search(line)
        if m:
            if m.group(6):                      # new format: class + detail
                main, detail = m.group(5), m.group(6)
            else:                               # older logs: detail only
                detail = m.group(5)
                main = TO_MAIN.get(detail, detail)
            if int(m.group(1)) in c["runs"]:
                c["dups"].add(int(m.group(1)))
            c["runs"][int(m.group(1))] = (int(m.group(2)), int(m.group(3)), int(m.group(4)), main, detail)
    flags = os.path.join(os.path.dirname(os.path.abspath(path)), "flags.txt")
    if c["runs"]:
        c["start"] = min(c["runs"])             # a part of a split campaign starts later
    if os.path.exists(flags):
        txt = open(flags).read()
        c["hidden"] = {int(x) for x in re.findall(r"-ffixed-x(\d+)", txt)}
        pool = re.search(r"-regPoolGPf=([X0-9,]+)", txt)
        if pool:   # RAT authors' fastX allocator: hidden = outside the pool, except zero, ra, sp,
                   # gp, tp and a0..a7 (argument registers stay in use for calls)
            keep = {int(x) for x in re.findall(r"X(\d+)", pool.group(1))} | set(range(0, 5)) | set(range(10, 18))
            c["hidden"] = set(range(32)) - keep
    return c


def summary(c):
    runs = [r for r in c["runs"].values() if r[3] != "NOINJ"]
    n = len(runs)
    cnt = collections.Counter(r[3] for r in c["runs"].values())
    fails = sum(cnt[k] for k in FAIL)
    return n, cnt, fails, (fails / n if n else 0.0)


def print_one(c):
    n, cnt, fails, fr = summary(c)
    title = f"{c['bench']}: {os.path.dirname(c['path']) or '.'}"
    print(f"\n{title}\n  fault-free run: {c['cycles']} cycles; {n} injections"
          + (f" ({cnt['NOINJ']} runs ended before the injection time, not counted)" if cnt["NOINJ"] else ""))
    for k in CLASSES:
        print(f"  {k:8s} {cnt[k]:6d}  {100 * cnt[k] / n if n else 0:5.1f}%")
    det = collections.Counter(r[4] for r in c["runs"].values())
    print("  detail: " + ", ".join(f"{k.lower()} {det[k]}" for k in DETAILS))
    if c.get("total"):                      # every run index must appear exactly once
        idx = sorted(c["runs"])
        missing = sorted(set(range(c["start"], c["total"])) - set(idx))
        if missing or c["dups"]:
            print(f"  WARNING: {len(missing)} runs missing (first: {missing[:10]}), "
                  f"{len(c['dups'])} repeated (first: {sorted(c['dups'])[:10]})")
    marg = 196 * math.sqrt(0.25 / n) if n else 0
    print(f"  failures (SDC+TIMEOUT) {fails} = {100 * fr:.1f}%   error margin at 95%: +/-{marg:.1f} points")
    per = collections.defaultdict(lambda: [0, 0])
    for r in c["runs"].values():
        if r[3] == "NOINJ":
            continue
        per[r[0]][0] += 1
        per[r[0]][1] += r[3] in FAIL
    print("  failures per injected register (injections / failures):")
    items = [f"{ABI[x]}{'*' if x in c['hidden'] else ''} {v[0]}/{v[1]}" for x, v in sorted(per.items())]
    for i in range(0, len(items), 8):
        print("    " + "   ".join(items[i:i + 8]))
    if c["hidden"]:
        h = [r for r in c["runs"].values() if r[0] in c["hidden"] and r[3] != "NOINJ"]
        hf = sum(r[3] in FAIL for r in h)
        print(f"  * = hidden from the critical function by RAT: {len(h)} injections, {hf} failures")


def main():
    camps = [load(p) for p in sys.argv[1:]]
    if not camps:
        sys.exit(__doc__)
    for c in camps:
        print_one(c)
    if len(camps) == 2:
        a, b = camps
        na, _, fa, fra = summary(a)
        nb, _, fb, frb = summary(b)
        print(f"\nComparison ({os.path.dirname(a['path'])} -> {os.path.dirname(b['path'])})")
        print(f"  failure rate {100 * fra:.1f}% -> {100 * frb:.1f}%, run time {a['cycles']} -> {b['cycles']} cycles"
              f" ({100 * (b['cycles'] / a['cycles'] - 1):+.1f}%)")
        if frb > 0 and fra > 0:
            print(f"  MWTF ratio (>1 = RAT build does more work between failures): "
                  f"{(fra * a['cycles']) / (frb * b['cycles']):.2f}")
        trans = collections.Counter()
        for i in sorted(set(a["runs"]) & set(b["runs"])):
            ca, cb = a["runs"][i][3], b["runs"][i][3]
            if "NOINJ" in (ca, cb):
                continue
            trans[("fail" if ca in FAIL else "ok", "fail" if cb in FAIL else "ok")] += 1
        print("  same faults, outcome in reference -> RAT build:")
        for k in [("fail", "ok"), ("ok", "fail"), ("fail", "fail"), ("ok", "ok")]:
            print(f"    {k[0]:4s} -> {k[1]:4s}: {trans[k]}")


if __name__ == "__main__":
    main()
