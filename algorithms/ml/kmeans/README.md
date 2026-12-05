# K-Means Clustering

## Objective
Partition N points in D dimensions into K clusters by minimising the within-cluster sum of squares (WCSS).

## Algorithm / Approach
- The first K input points are the initial centroids (reproducible).
- **Assignment step:** every point goes to the nearest centroid (Euclidean distance).
- **Update step:** every centroid becomes the mean of its points; an empty cluster keeps its previous centroid.
- Stops when no point changes cluster, or the largest centroid shift is <= TOLERANCE, or MAX_ITERATIONS is reached. WCSS is computed at the end inside the timed call.

## Input Format
```
N D K
x0_1 ... x0_D
...
x(N-1)_1 ... x(N-1)_D
MAX_ITERATIONS n
TOLERANCE epsilon
```
N, D, K, tolerance and iteration limit must be positive and K <= N.

## Output Format
```
Algorithm: K-Means Clustering
K: 2
Point assignments:
0 0
...
Final centroids:
0: 1.250000 1.500000
...
WCSS: 7.875000
Iterations: 3
Converged: true
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `kmeans.hpp / kmeans.cpp` | `kmeans(points, params)` |
| `driver.cpp` | reads the points, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make kmeans
./build/kmeans algorithms/ml/kmeans/tests/km_01.txt
./build/kmeans --all algorithms/ml/kmeans/tests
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
| km_example.txt | Points | N = 6, D = 2, K = 2 | WCSS 7.88, 3 iterations | WCSS 7.88, 3 iterations | 0.000522 | Pass |
| km_01.txt | Points (Gaussian blobs) | N = 100, D = 2, K = 3 | WCSS 7562.44, 5 iterations | WCSS 7562.44, 5 iterations | 0.009711 | Pass |
| km_02.txt | Points (Gaussian blobs) | N = 1000, D = 2, K = 5 | WCSS 147564.04, 5 iterations | WCSS 147564.04, 5 iterations | 0.066696 | Pass |
| km_03.txt | Points (Gaussian blobs) | N = 10000, D = 5, K = 8 | WCSS 2893659.76, 27 iterations | WCSS 2893659.76, 27 iterations | 10.424322 | Pass |
| km_04.txt | Points (Gaussian blobs) | N = 100000, D = 5, K = 10 | WCSS 53661035.60, 158 iterations | WCSS 53661035.60, 158 iterations | 715.289352 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/kmeans.md`.

## Complexity
Time O(iterations * N * K * D). Space O(N * D + K * D).

## References
- Stanford CS229 notes on K-Means: https://cs229.stanford.edu/summer2023/cs229-notes7a.pdf
