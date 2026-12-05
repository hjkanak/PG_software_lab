# Results: floyd_warshall

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| fw_10.txt | 10 | 0.001316 | Pass |
| fw_100.txt | 100 | 0.382366 | Pass |
| fw_500.txt | 500 | 81.113452 | Pass |
| fw_1000.txt | 1000 | 728.920537 | Pass |
| fw_2000.txt | 2000 | 7366.927094 | Pass |
| fw_example.txt | 5 | 0.000303 | Pass |
| fw_negative_cycle.txt | 3 | 0.000144 | Pass |
