# Results: bellman_ford

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| bf_10.txt | 10 30 | 0.000301 | Pass |
| bf_100.txt | 100 300 | 0.002174 | Pass |
| bf_10000.txt | 10000 30000 | 1.212296 | Pass |
| bf_50000.txt | 50000 150000 | 9.015819 | Pass |
| bf_100000.txt | 100000 300000 | 14.280522 | Pass |
| bf_example.txt | 5 10 | 0.000197 | Pass |
| bf_negative_cycle.txt | 3 3 | 0.000088 | Pass |
