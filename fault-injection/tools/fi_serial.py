"""
Capture a fault-injection campaign from the board's UART into a file (runs on Windows or Linux).

  py -m pip install pyserial                      (once)
  py fi_serial.py COMx fi_ref.log   (Windows: the serial adapter port; on Linux e.g. /dev/ttyUSB0)

Start this first, then program the FPGA or press the board's reset button: the campaign starts
when the processor starts. The script stops at the DONE line. Afterwards, in WSL:
  python3 tools/fi_report.py fi_ref.log fi_rat.log
"""
import sys
import time

import serial

port, out = sys.argv[1], sys.argv[2]
with serial.Serial(port, 19200, timeout=1) as s, open(out, "w") as f:
    n, t0 = 0, time.time()
    while True:
        line = s.readline().decode(errors="ignore").strip()
        if not line:
            continue
        f.write(line + "\n")
        f.flush()
        if line.startswith("FI "):
            n += 1
            if n % 100 == 0:
                print(f"{n} runs, {time.time() - t0:.0f} s")
        elif line.startswith(("FIBENCH", "FISUM", "FIERROR", "FIRESET")):
            print(line)
        if line.startswith("DONE"):
            break
print(f"saved {out}")
