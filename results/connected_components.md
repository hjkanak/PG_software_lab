# Results: connected_components

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| cc_10.txt | 10 10 | 0.000175 | Pass |
| cc_100.txt | 100 100 | 0.000809 | Pass |
| cc_10000.txt | 10000 10000 | 0.153147 | Pass |
| cc_50000.txt | 50000 50000 | 0.849716 | Pass |
| cc_100000.txt | 100000 100000 | 2.284432 | Pass |
| cc_example.txt | 8 4 | 0.000184 | Pass |
