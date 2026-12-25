# Runs every experiment 3 times and writes the medians to runs/tables.md
# usage: make && python3 experiments.py
import csv
import subprocess
from statistics import median

REPEAT = 3


def read_csv(path):
    with open(path) as f:
        return list(csv.DictReader(f))


def measure(folder):
    """Returns the metrics of one run."""
    summary = read_csv(folder + "/summary.csv")[0]
    events = read_csv(folder + "/events.csv")
    rows = read_csv(folder + "/results.csv")

    m = {k: float(summary[k]) for k in
         ["completed", "elapsed_ms", "throughput", "mean_resource_ms",
          "mean_commit_wait_ms", "bad_reads"]}
    m["max_queue"] = max((int(e["a"]) for e in events if e["event"] == "enqueue"), default=0)
    m["max_readers"] = max((int(e["a"]) for e in events if e["event"] == "read_enter"), default=0)

    # mean resource wait of light and heavy submissions (for mixed.csv)
    for name, need in [("light_ms", ("1", "2", "0")), ("heavy_ms", ("2", "6", "1"))]:
        times = [float(r["resource_ms"]) for r in rows
                 if (r["cpu"], r["mem"], r["gpu"]) == need]
        m[name] = sum(times) / len(times) if times else 0
    return m


def experiment(name, args):
    runs = []
    for i in range(1, REPEAT + 1):
        folder = f"runs/{name}_{i}"
        subprocess.run(["./minijudge", *args.split(), "--out", folder], check=True)
        runs.append(measure(folder))
    return {key: median(r[key] for r in runs) for key in runs[0]}


def table(title, configs, columns):
    lines = [f"\n### {title}\n",
             "| run | " + " | ".join(columns) + " |",
             "|---" * (len(columns) + 1) + "|"]
    for name, args in configs:
        m = experiment(name, args)
        lines.append(f"| {name} | " + " | ".join(f"{m[c]:.2f}" for c in columns) + " |")
    return "\n".join(lines) + "\n"


light = "--input workloads/light.csv --mode slots --board global --readers 0 --queue 4 --slots 3"
gpu = "--input workloads/gpu_busy.csv --mode multi --board global"
board = "--mode multi --readers 6"

report = ""
report += table("A1: queue of size 1",
                [("q1", "--input workloads/burst.csv --queue 1 --workers 8 --mode slots --board global")],
                ["completed", "max_queue", "elapsed_ms"])
report += table("A2: number of workers",
                [(f"w{n}", f"{light} --workers {n}") for n in (1, 4, 8)],
                ["completed", "elapsed_ms", "throughput", "mean_resource_ms"])
report += table("B1: resource bottleneck",
                [("gpu1", gpu + " --gpu 1"), ("gpu2", gpu + " --gpu 2"),
                 ("cpu16", gpu + " --gpu 1 --cpu 16")],
                ["throughput", "elapsed_ms", "mean_resource_ms"])
report += table("B2: light and heavy resource wait in mixed",
                [("mixed", "--input workloads/mixed.csv --mode multi --board rw")],
                ["light_ms", "heavy_ms"])
report += table("C: global vs rw",
                [(f"{b}{ms}", f"{board} --board {b} --read-ms {ms}")
                 for ms in (15, 0) for b in ("global", "rw")],
                ["elapsed_ms", "throughput", "max_readers", "bad_reads", "mean_commit_wait_ms"])

with open("runs/tables.md", "w") as f:
    f.write(report)
print(report)
