"""Plot robot.csv: path (y vs x) plus x, y, theta over time.
Usage: python plot_robot.py [robot.csv] [--v 1.0] [--w 0.5] [--no-ref]
"""
import argparse, math
import pandas as pd
import matplotlib.pyplot as plt

p = argparse.ArgumentParser()
p.add_argument("csv", nargs="?", default="robot.csv")
p.add_argument("--v", type=float, default=1.0, help="forward speed used in the sim")
p.add_argument("--w", type=float, default=0.5, help="turn rate used in the sim")
p.add_argument("--no-ref", action="store_true", help="hide the exact circle")
args = p.parse_args()

df = pd.read_csv(args.csv)
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# Path
ax1.plot(df.x, df.y, label="simulated path")
ax1.plot(df.x.iloc[0], df.y.iloc[0], "go", label="start")
ax1.plot(df.x.iloc[-1], df.y.iloc[-1], "rx", markersize=10, label="end")
if not args.no_ref and args.w != 0:
    r = args.v / args.w                      # exact circle: radius v/w, centre (0, r)
    a = [i * 2 * math.pi / 400 for i in range(401)]
    ax1.plot([r * math.sin(t) for t in a], [r - r * math.cos(t) for t in a],
             "--", label=f"exact circle (r = {r:g})")
ax1.set_xlabel("x"); ax1.set_ylabel("y"); ax1.set_title("Path")
ax1.set_aspect("equal"); ax1.grid(True); ax1.legend()

# States over time
ax2.plot(df.t, df.x, label="x")
ax2.plot(df.t, df.y, label="y")
ax2.plot(df.t, df.theta, label="theta")
ax2.set_xlabel("t"); ax2.set_title("States"); ax2.grid(True); ax2.legend()

plt.tight_layout(); plt.show()