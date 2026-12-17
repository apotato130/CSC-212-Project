import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent
with (folder / "results.csv").open(newline="") as source:
    rows = list(csv.DictReader(source))

sizes = [int(row["songs"]) for row in rows]
figure, axes = plt.subplots(1, 2, figsize=(10, 4), layout="constrained")
metrics = [
    ("build_ms", "Index construction", "Time (ms)"),
    ("ns_per_query", "Prefix lookup", "Time per query (ns)"),
]
for axis, (metric, title, unit) in zip(axes, metrics):
    for index, label in [("trie", "Trie"), ("sorted", "Sorted array")]:
        values = [float(row[f"{index}_{metric}"]) for row in rows]
        axis.plot(sizes, values, marker="o", label=label)
    axis.set_xscale("log")
    axis.set_xticks(sizes, [f"{size // 1000}k" for size in sizes])
    axis.set(xlabel="Songs", ylabel=unit, title=title)
    axis.grid(alpha=0.25)
    axis.legend()

figure.savefig(folder / "timings.svg")