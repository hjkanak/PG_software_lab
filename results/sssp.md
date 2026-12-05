# Results: sssp

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| sssp_10.txt | 10 30 | 0.000558 | Pass |
| sssp_100.txt | 100 300 | 0.005435 | Pass |
| sssp_10000.txt | 10000 30000 | 1.977606 | Pass |
| sssp_50000.txt | 50000 150000 | 13.063118 | Pass |
| sssp_100000.txt | 100000 300000 | 27.707125 | Pass |
| sssp_example.txt | 5 6 | 0.000329 | Pass |
