# GEMM - General Matrix Multiplication

## Objective
Multiply an M x K matrix A by a K x N matrix B with a simple triple-loop version and a blocking (tiled) version, and compare their results and times.

## Algorithm / Approach
- **Simple:** for every `C[i][j]` sum `A[i][k] * B[k][j]` over `k` (direct nested loops).
- **Blocking:** the three loops run over `block_size x block_size` tiles, so a tile of A, B and C stays in cache while it is reused. Inside a tile the loop order is `i, k, j`, which walks both B and C row by row.
- Matrices are row-major arrays of `long long`, so both versions give exactly the same integers.

## Input Format
```
M K N
A row 0 values
...
A row M-1 values
B row 0 values
...
B row K-1 values
```
Integer values, one matrix row per line. M, K, N must be positive.

## Output Format
```
Algorithm: GEMM Simple
Result matrix: ...
Execution time: <value> ms

Algorithm: GEMM Blocking
Block size: <value>
Result matrix: ...
Execution time: <value> ms

Results match: yes
```

## File Structure
| File | Purpose |
|---|---|
| `gemm.hpp / gemm.cpp` | `Matrix` type, `gemm_simple`, `gemm_blocking` |
| `driver.cpp` | reads the file, times both versions, prints results, checks they are equal |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make gemm
./build/gemm algorithms/matrix/gemm/tests/gemm_test_03.txt          # default block size 64
./build/gemm algorithms/matrix/gemm/tests/gemm_test_03.txt 32       # block size 32
./build/gemm --all algorithms/matrix/gemm/tests --runs 5
```

## Timing
Only the algorithm call is timed (`std::chrono::steady_clock`, reported in ms). File reading, parsing,
validation, CSR conversion, printing and the result checks are outside the timer. The algorithm's own
working arrays are allocated inside the call, so they are part of the measured time.
`--runs N` repeats the call N times and reports the average.

## Test Cases and Results

All tests were run on one machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic; compiler g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0; flags `-std=c++17 -O2 -Wall -Wextra`. The time is the average of 5 runs of the algorithm call only, in milliseconds. Every test completed.

| Test File | Input Type | Input Size | Expected Output | Actual Output | Algorithm Time (ms), Simple / Blocking | Status |
|---|---|---|---|---|---|---|
| gemm_test_01.txt | Matrix | 2x3 and 3x2 | sum of all entries of C = 415 | sum of all entries of C = 415 (Simple), 415 (Blocking) | 0.000060 (Simple) / 0.000073 (Blocking) | Pass |
| gemm_test_02.txt | Matrix | 10x10 and 10x10 | sum of all entries of C = 21835 | sum of all entries of C = 21835 (Simple), 21835 (Blocking) | 0.000418 (Simple) / 0.000463 (Blocking) | Pass |
| gemm_test_03.txt | Matrix | 100x100 and 100x100 | sum of all entries of C = 20399548 | sum of all entries of C = 20399548 (Simple), 20399548 (Blocking) | 0.427212 (Simple) / 0.404627 (Blocking) | Pass |
| gemm_test_04.txt | Matrix | 300x200 and 200x250 | sum of all entries of C = 303536784 | sum of all entries of C = 303536784 (Simple), 303536784 (Blocking) | 5.880880 (Simple) / 6.729248 (Blocking) | Pass |
| gemm_test_05.txt | Matrix | 500x500 and 500x500 | sum of all entries of C = 2527245588 | sum of all entries of C = 2527245588 (Simple), 2527245588 (Blocking) | 57.461726 (Simple) / 53.953450 (Blocking) | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/gemm.md`.

## Complexity
Time O(M*K*N) for both versions; blocking improves cache reuse, not the operation count. Space O(M*K + K*N + M*N).

## References
- Any standard treatment of cache blocking (loop tiling) for matrix multiplication.
