import sys, math
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv(sys.argv[1] if len(sys.argv) > 1 else "oscillator.csv")

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11,4))

ax1.plot(df.t, df.x, label="simulated x")
ax1.plot(df.t, [math.cos(t) for t in df.t], '--', label="exact cos(t)")
ax1.set_xlabel("t"); ax1.legend(); ax1.grid(True)

ax2.plot(df.x, df.v)
ax2.set_xlabel("x"); ax2.set_ylabel("v"); ax2.set_aspect("equal"); ax2.grid(True)

plt.tight_layout(); plt.show()