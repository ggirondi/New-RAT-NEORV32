"""
Cut the UART log of a multi-campaign image (tools/fi_multi.sh) into one log per unit and
report each with fi_report.py.

  python3 tools/fi_split.py <log> <out dir of fi_multi.sh>

Writes <out dir>/<label>/fi.log next to that unit's flags.txt (so the report marks the
registers hidden by RAT), then prints every unit's report and a one-line summary per unit.
"""
import os
import re
import subprocess
import sys

UNIT = re.compile(r"FIUNIT (\d+) of (\d+) (\S+)")
KEEP = ("FIBENCH", "FI ", "FISUM", "FIRESET", "FIWARN", "FIERROR")


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    log, out = sys.argv[1], sys.argv[2]
    parts, cur, total = {}, None, None
    with open(log, errors="replace") as f:
        for raw in f:
            line = raw.strip()
            if "UART: " in line:            # GHDL log: the text follows "UART: "
                line = line.split("UART: ", 1)[1]
            m = UNIT.match(line)
            if m:
                cur, total = m.group(3), int(m.group(2))
                if cur in parts:
                    print(f"note: unit {cur} started again (campaign restarted?): keeping the last start")
                parts[cur] = []
                continue
            if cur and line.startswith(KEEP):
                parts[cur].append(line)
    if not parts:
        sys.exit("no FIUNIT line: not a multi-campaign log (use fi_report.py directly)")
    if total and len(parts) < total:
        print(f"note: {len(parts)} of {total} units in this log (campaign not finished?)")
    sums = []
    for label, lines in parts.items():
        d = os.path.join(out, label)
        os.makedirs(d, exist_ok=True)
        path = os.path.join(d, "fi.log")
        with open(path, "w") as f:
            f.write("\n".join(lines) + "\n")
        print(f"\n===== {label}  ({path})")
        r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                          "fi_report.py"), path],
                           capture_output=True, text=True)
        print(r.stdout + r.stderr, end="")
        head = next((l for l in lines if l.startswith("FIBENCH")), "")
        fs = next((l for l in lines if l.startswith("FISUM")), "FISUM (missing: unit not finished)")
        cyc = re.search(r"cycles (\d+)", head)
        sums.append(f"{label:12s} cycles {cyc.group(1) if cyc else '?':>9s}  {fs}")
    print("\n===== summary")
    print("\n".join(sums))


if __name__ == "__main__":
    main()
