# Results: gemm

- Date: 2026-12-05
- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Flags: -std=c++17 -O2 -Wall -Wextra
- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)
- Driver options: --runs 5

| Test File | Input (first line) | Algorithm Time (ms) | Status |
|---|---|---|---|
| gemm_test_01.txt | 2 3 2 | 0.000060/0.000073 | Pass |
| gemm_test_02.txt | 10 10 10 | 0.000418/0.000463 | Pass |
| gemm_test_03.txt | 100 100 100 | 0.427212/0.404627 | Pass |
| gemm_test_04.txt | 300 200 250 | 5.880880/6.729248 | Pass |
| gemm_test_05.txt | 500 500 500 | 57.461726/53.953450 | Pass |
