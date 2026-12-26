
### A1: queue of size 1

| run | completed | max_queue | elapsed_ms |
|---|---|---|---|
| q1 | 200.00 | 1.00 | 197.37 |

### A2: number of workers

| run | completed | elapsed_ms | throughput | mean_resource_ms |
|---|---|---|---|---|
| w1 | 80.00 | 1641.07 | 48.75 | 0.14 |
| w4 | 80.00 | 553.86 | 144.44 | 6.68 |
| w8 | 80.00 | 557.01 | 143.62 | 32.69 |

### B1: resource bottleneck

| run | throughput | elapsed_ms | mean_resource_ms |
|---|---|---|---|
| gpu1 | 28.04 | 1283.87 | 215.65 |
| gpu2 | 56.13 | 641.41 | 89.93 |
| cpu16 | 28.02 | 1284.96 | 215.91 |

### B2: light and heavy resource wait in mixed

| run | light_ms | heavy_ms |
|---|---|---|
| mixed | 33.56 | 81.58 |

### C: global vs rw

| run | elapsed_ms | throughput | max_readers | bad_reads | mean_commit_wait_ms |
|---|---|---|---|---|---|
| global15 | 1132.53 | 52.98 | 1.00 | 0.00 | 83.62 |
| rw15 | 881.99 | 68.03 | 6.00 | 0.00 | 8.98 |
| global0 | 890.06 | 67.41 | 1.00 | 0.00 | 0.01 |
| rw0 | 880.20 | 68.17 | 3.00 | 0.00 | 0.00 |
