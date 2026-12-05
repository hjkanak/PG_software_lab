# Results: kmeans

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| km_01.txt | 100 2 3 | 0.009711 | Pass |
| km_02.txt | 1000 2 5 | 0.066696 | Pass |
| km_03.txt | 10000 5 8 | 10.424322 | Pass |
| km_04.txt | 100000 5 10 | 715.289352 | Pass |
| km_example.txt | 6 2 2 | 0.000522 | Pass |
