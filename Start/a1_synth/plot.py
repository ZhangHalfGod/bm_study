#!/usr/bin/env python3
"""Read stereo.txt dumped by a1_synth and print / plot the first few cycles."""
import sys

path = sys.argv[1] if len(sys.argv) > 1 else "stereo.txt"

idx, ch1, ch2 = [], [], []
with open(path) as f:
    header = f.readline()
    for line in f:
        parts = line.split()
        if len(parts) < 3:
            continue
        idx.append(int(parts[0]))
        ch1.append(int(parts[1]))
        ch2.append(int(parts[2]))

n = len(ch1)
print("samples:", n)
if n == 0:
    sys.exit(1)

print("ch1 min/max:", min(ch1), max(ch1))
print("ch2 min/max:", min(ch2), max(ch2))
print("first 8 ch1:", ch1[:8])

try:
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    show = min(n, 192)  # 4 cycles @ 48 samples/cycle
    fig, ax = plt.subplots(figsize=(10, 4))
    ax.plot(idx[:show], ch1[:show], label="ch1 phase=0")
    ax.plot(idx[:show], ch2[:show], label="ch2 phase=pi", alpha=0.8)
    ax.set_xlabel("sample")
    ax.set_ylabel("int32")
    ax.set_title("A1 stereo sine (first 4 cycles)")
    ax.legend()
    ax.grid(True, alpha=0.3)
    fig.tight_layout()
    fig.savefig("stereo.png", dpi=120)
    print("wrote stereo.png")
except ImportError:
    print("matplotlib not installed; skip png (pip install matplotlib if you want a plot)")
