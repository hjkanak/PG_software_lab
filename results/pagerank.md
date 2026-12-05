# Results: pagerank

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| pagerank_10.txt | 10 40 | 0.000987 | Pass |
| pagerank_100.txt | 100 400 | 0.007640 | Pass |
| pagerank_1000.txt | 1000 4000 | 0.071270 | Pass |
| pagerank_10000.txt | 10000 40000 | 2.481076 | Pass |
| pagerank_50000.txt | 50000 200000 | 9.326150 | Pass |
| pagerank_example.txt | 4 4 | 0.000299 | Pass |
