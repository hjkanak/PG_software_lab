# Results: dfs

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| dfs_10.txt | 10 30 | 0.000486 | Pass |
| dfs_100.txt | 100 300 | 0.002104 | Pass |
| dfs_10000.txt | 10000 30000 | 0.340848 | Pass |
| dfs_50000.txt | 50000 150000 | 2.354951 | Pass |
| dfs_100000.txt | 100000 300000 | 6.054134 | Pass |
| dfs_example.txt | 5 5 | 0.000308 | Pass |
