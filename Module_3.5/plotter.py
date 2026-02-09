import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
df = pd.read_csv("speedup.csv")

plt.figure(figsize=(11, 7))

# Plot one line per thread count
for threads, group in df.groupby("Threads"):
    plt.plot(
        group["ChunkSize"],
        group["Speedup"],
        marker='o',
        label=f"{threads} threads"
    )

plt.xscale("log")
plt.xlabel("Chunk Size (log scale)")
plt.ylabel("Speedup")
plt.title("Chunk Size vs Speedup for Different Thread Counts")
plt.grid(True, which="both", linestyle="--", linewidth=0.5)
plt.legend()
plt.tight_layout()
plt.show()
