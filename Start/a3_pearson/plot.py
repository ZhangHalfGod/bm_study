#!/usr/bin/env python3
"""Plot A3 channel pairs: time-domain overlay + Lissajous (x vs y)."""
import math
import sys

try:
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
except ImportError:
    print("need matplotlib: pip install matplotlib")
    sys.exit(1)

FS, FREQ, N, AMP = 48000, 1000.0, 4800, 0x7FFFFF
PI = math.pi


def synth(phase):
    return [
        int(AMP * math.sin(2 * PI * FREQ / FS * i + phase))
        for i in range(N)
    ]


x = synth(0.0)
y0 = synth(0.0)
y90 = synth(PI / 2)
ypi = synth(PI)

show = 192  # 4 cycles
t = list(range(show))

fig, axes = plt.subplots(2, 3, figsize=(12, 6.5))
pairs = [
    ("same phase  r ≈ +1", y0, "#1f77b4"),
    ("90°  r ≈ 0", y90, "#ff7f0e"),
    ("opposite  r ≈ -1", ypi, "#2ca02c"),
]

for col, (title, y, color) in enumerate(pairs):
    ax = axes[0][col]
    ax.plot(t, x[:show], color="#4c78a8", lw=1.2, label="x")
    ax.plot(t, y[:show], color=color, lw=1.2, alpha=0.85, label="y")
    ax.set_title(title)
    ax.set_xlabel("sample")
    ax.set_ylabel("int32")
    ax.legend(loc="upper right", fontsize=8)
    ax.grid(True, alpha=0.3)

    axl = axes[1][col]
    axl.plot(x[:show], y[:show], color=color, lw=1.0)
    axl.set_xlabel("x")
    axl.set_ylabel("y")
    axl.set_aspect("equal")
    axl.set_title("Lissajous")
    axl.grid(True, alpha=0.3)

fig.suptitle("A3 Pearson: waveform (top) and XY Lissajous (bottom)", fontsize=13)
fig.tight_layout()
out = "a3_lissajous.png"
fig.savefig(out, dpi=120)
print("wrote", out)
