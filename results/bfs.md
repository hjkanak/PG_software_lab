# Results: bfs

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| bfs_10.txt | 10 30 | 0.000230 | Pass |
| bfs_100.txt | 100 300 | 0.001068 | Pass |
| bfs_10000.txt | 10000 30000 | 0.212728 | Pass |
| bfs_50000.txt | 50000 150000 | 1.301161 | Pass |
| bfs_100000.txt | 100000 300000 | 2.884697 | Pass |
| bfs_example.txt | 5 5 | 0.000155 | Pass |
