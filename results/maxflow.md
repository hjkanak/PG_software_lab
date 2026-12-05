# Results: maxflow

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| maxflow_10.txt | 10 40 | 0.002464 | Pass |
| maxflow_100.txt | 100 400 | 0.026540 | Pass |
| maxflow_1000.txt | 1000 4000 | 0.368467 | Pass |
| maxflow_10000.txt | 10000 40000 | 9.070948 | Pass |
| maxflow_50000.txt | 50000 200000 | 48.490796 | Pass |
| maxflow_example.txt | 6 10 | 0.001001 | Pass |
