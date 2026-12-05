# Results: mst

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| mst_10.txt | 10 30 | 0.000772/0.000800 | Pass |
| mst_100.txt | 100 300 | 0.007452/0.008637 | Pass |
| mst_10000.txt | 10000 30000 | 3.518661/6.170433 | Pass |
| mst_50000.txt | 50000 150000 | 14.102878/23.097295 | Pass |
| mst_100000.txt | 100000 300000 | 28.518797/63.684951 | Pass |
| mst_example.txt | 5 7 | 0.000470/0.000308 | Pass |
