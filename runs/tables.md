
### A1: queue of size 1

| run | completed | max_queue | elapsed_ms |
|---|---|---|---|
| q1 | 200.00 | 1.00 | 175.02 |

### A2: number of workers

| run | completed | elapsed_ms | throughput | mean_resource_ms |
|---|---|---|---|---|
| w1 | 80.00 | 1617.80 | 49.45 | 0.03 |
| w4 | 80.00 | 545.80 | 146.57 | 6.57 |
| w8 | 80.00 | 546.48 | 146.39 | 32.11 |

### B1: resource bottleneck

| run | throughput | elapsed_ms | mean_resource_ms |
|---|---|---|---|
| gpu1 | 28.31 | 1271.62 | 214.24 |
| gpu2 | 56.33 | 639.09 | 89.23 |
| cpu16 | 28.34 | 1270.45 | 214.15 |

### B2: light and heavy resource wait in mixed

| run | light_ms | heavy_ms |
|---|---|---|
| mixed | 26.46 | 109.57 |

### C: global vs rw

| run | elapsed_ms | throughput | max_readers | bad_reads | mean_commit_wait_ms |
|---|---|---|---|---|---|
| global15 | 1092.27 | 54.93 | 1.00 | 0.00 | 81.98 |
| rw15 | 913.19 | 65.70 | 6.00 | 0.00 | 7.78 |
| global0 | 888.23 | 67.55 | 1.00 | 0.00 | 0.00 |
| rw0 | 893.13 | 67.18 | 1.00 | 0.00 | 0.00 |
