# Results: fastmap

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| fm_01.txt | 10 2 | 0.001872 | Pass |
| fm_02.txt | 100 2 | 0.003817 | Pass |
| fm_03.txt | 1000 3 | 0.032239 | Pass |
| fm_04.txt | 10000 3 | 0.430832 | Pass |
| fm_example.txt | 5 2 | 0.019093 | Pass |
