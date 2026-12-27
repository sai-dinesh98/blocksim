"""Plot a go-to-goal run.
Usage: python plot_goto.py [robot_goto.csv] [--goal 3 4] [--tol 0.05]
Expects CSV columns: t,x,y,theta,v,w
"""
import argparse, math
import pandas as pd
import matplotlib.pyplot as plt

p = argparse.ArgumentParser()
p.add_argument("csv", nargs="?", default="path.csv")
p.add_argument("--goal", nargs=2, type=float, default=[3.0, 4.0], metavar=("XG", "YG"))
p.add_argument("--tol", type=float, default=0.05, help="arrival tolerance used in the sim")
args = p.parse_args()
xg, yg = args.goal

df = pd.read_csv(args.csv)
dist = ((df.x - xg) ** 2 + (df.y - yg) ** 2) ** 0.5

fig, axs = plt.subplots(2, 2, figsize=(12, 8))
ax_path, ax_ctrl, ax_dist, ax_th = axs.flat

# 1. Path
ax_path.plot(df.x, df.y, label="path")
ax_path.plot(df.x.iloc[0], df.y.iloc[0], "go", label="start")
ax_path.plot(xg, yg, "r*", markersize=14, label="goal")
ax_path.add_patch(plt.Circle((xg, yg), args.tol, fill=False, ls="--", color="r"))
ax_path.plot(df.x.iloc[-1], df.y.iloc[-1], "kx", markersize=10, label="end")
ax_path.set_aspect("equal"); ax_path.grid(True); ax_path.legend()
ax_path.set_title("Path"); ax_path.set_xlabel("x"); ax_path.set_ylabel("y")

# 2. Controller outputs
ax_ctrl.plot(df.t, df.v, label="v")
ax_ctrl.plot(df.t, df.w, label="ω")
ax_ctrl.axhline(0, color="k", lw=0.5)
ax_ctrl.set_title("Controller outputs"); ax_ctrl.set_xlabel("t"); ax_ctrl.grid(True); ax_ctrl.legend()

# 3. Distance to goal
ax_dist.plot(df.t, dist, label="distance to goal")
ax_dist.axhline(args.tol, color="r", ls="--", label=f"tolerance {args.tol:g}")
ax_dist.set_yscale("log")
ax_dist.set_title("Distance to goal (log scale)"); ax_dist.set_xlabel("t"); ax_dist.grid(True, which="both"); ax_dist.legend()

# 4. Heading vs direction to goal
ax_th.plot(df.t, df.theta, label="θ (heading)")
ax_th.axhline(math.atan2(yg - df.y.iloc[0], xg - df.x.iloc[0]), color="r", ls="--", label="initial direction to goal")
ax_th.set_title("Heading"); ax_th.set_xlabel("t"); ax_th.grid(True); ax_th.legend()

final = dist.iloc[-1]
print(f"final position: ({df.x.iloc[-1]:.4f}, {df.y.iloc[-1]:.4f})   distance to goal: {final:.4f}   "
      f"{'PASS' if final < args.tol else 'FAIL'} (T2)")
plt.tight_layout(); plt.show()