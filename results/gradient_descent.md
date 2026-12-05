# Results: gradient_descent

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| gd_01.txt | DEGREE 2 | 0.000378 | Pass |
| gd_02.txt | DEGREE 4 | 0.001482 | Pass |
| gd_03.txt | DEGREE 6 | 0.003908 | Pass |
| gd_04.txt | DEGREE 8 | 0.020936 | Pass |
| gd_05.txt | DEGREE 10 | 0.040963 | Pass |
