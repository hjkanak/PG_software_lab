# FastMap

## Objective
Map N objects, known only through pairwise distances, to k-dimensional Euclidean coordinates whose distances approximate the originals.

## Algorithm / Approach
- **Pivots:** a pseudo-random object (fixed seed 42, reproducible) is chosen, then the farthest object from it, then the farthest from that one, repeated once.
- **Projection:** every object gets its coordinate on the line through the two pivots from the law of cosines: `x = (d(a,i)^2 + d(a,b)^2 - d(b,i)^2) / (2 d(a,b))`.
- **Deflation:** distances for the next dimension use `d'^2 = d^2 - sum over finished dimensions (x_i - x_j)^2`. This is computed on demand from the original matrix, which is therefore never copied or modified.
- The average distance error `mean |original - embedded|` over all pairs is printed after the timer stops.

## Input Format
```
N K
d(0,0) ... d(0,N-1)
...
d(N-1,0) ... d(N-1,N-1)
```
Full symmetric matrix, zero diagonal, non-negative entries, `0 < K < N`. A non-square, non-symmetric or negative matrix is rejected.

## Output Format
```
Algorithm: FastMap
Target dimensions: 2
Pivots per dimension:
Dim 1: 1 3
Dim 2: 0 4
Object coordinates:
0: 1.666667 0.000000
...
Execution time: <value> ms
Average distance error: <value>
```

## File Structure
| File | Purpose |
|---|---|
| `fastmap.hpp / fastmap.cpp` | `fastmap`, `fastmap_average_error` |
| `driver.cpp` | reads and validates the matrix, times the algorithm, prints |
| `tests/` | test inputs |

## Compilation and Execution
```bash
make fastmap
./build/fastmap algorithms/ml/fastmap/tests/fm_01.txt
./build/fastmap --all algorithms/ml/fastmap/tests
```

## Timing
Only the algorithm call is timed (`std::chrono::steady_clock`, reported in ms). File reading, parsing,
validation, CSR conversion, printing and the result checks are outside the timer. The algorithm's own
working arrays are allocated inside the call, so they are part of the measured time.
`--runs N` repeats the call N times and reports the average.

## Test Cases and Results

All tests were run on one machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic; compiler g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0; flags `-std=c++17 -O2 -Wall -Wextra`. The time is the average of 5 runs of the algorithm call only, in milliseconds. Every test completed.

| Test File | Input Type | Input Size | Expected Output | Actual Output | Algorithm Time (ms) | Status |
|---|---|---|---|---|---|---|
| fm_example.txt | Distance matrix | N = 5, k = 2 | average distance error 0.3648 | average distance error 0.3648 | 0.019093 | Pass |
| fm_01.txt | Distance matrix (Euclidean, 5-D source points) | N = 10, k = 2 | average distance error 21.6901 | average distance error 21.6901 | 0.001872 | Pass |
| fm_02.txt | Distance matrix | N = 100, k = 2 | average distance error 33.1614 | average distance error 33.1614 | 0.003817 | Pass |
| fm_03.txt | Distance matrix | N = 1000, k = 3 | average distance error 22.4853 | average distance error 22.4853 | 0.032239 | Pass |
| fm_04.txt | Distance matrix (about 1 GB of text) | N = 10000, k = 3 | average distance error 22.2759 | average distance error 22.2759 | 0.430832 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/fastmap.md`.

## Complexity
Time O(N * k^2) for the embedding (k dimensions, O(N) distance evaluations of cost O(k) each); O(N^2 * k) for the error statistic. Space O(N^2) for the input matrix plus O(N * k).

## References
- C. Faloutsos and K.-I. Lin, "FastMap: a fast algorithm for indexing, data-mining and visualization of traditional and multimedia datasets", SIGMOD 1995: https://dl.acm.org/doi/10.1145/568271.223812
