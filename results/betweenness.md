# Results: betweenness

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| bc_10.txt | 10 30 | 0.002518 | Pass |
| bc_100.txt | 100 300 | 0.488902 | Pass |
| bc_1000.txt | 1000 3000 | 54.612275 | Pass |
| bc_5000.txt | 5000 15000 | 1513.424380 | Pass |
| bc_10000.txt | 10000 30000 | 6410.887440 | Pass |
| bc_example.txt | 5 4 | 0.000589 | Pass |
