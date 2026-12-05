# Floyd-Warshall - All-Pairs Shortest Paths

## Objective
Compute the shortest distance between every pair of vertices, allowing negative edges, and detect negative cycles.

## Algorithm / Approach
- Dynamic programming: for every intermediate vertex `k`, `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`.
- The dense matrix is read straight from the file (no CSR conversion) and updated in place.
- After the triple loop the diagonal is checked: a negative `dist[i][i]` means a negative cycle, and `Negative cycle: true` is printed instead of the matrix.
- Values are clamped so that a negative cycle cannot overflow the integers.

## Input Format
```
V
row 0 values
...
row V-1 values
```
Each row has V entries: an integer weight or the token `INF`. The diagonal must be 0.

## Output Format
```
Algorithm: Floyd-Warshall
Distance matrix:
0 1 -3 2 -4
...
Negative cycle: none
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `floyd_warshall.hpp / floyd_warshall.cpp` | `read_fw_matrix`, `floyd_warshall` |
| `driver.cpp` | reads the matrix, runs the algorithm on a fresh copy for every timed run, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make floyd_warshall
./build/floyd_warshall algorithms/graph/floyd_warshall/tests/fw_10.txt
./build/floyd_warshall --all algorithms/graph/floyd_warshall/tests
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
| fw_example.txt | Adjacency matrix | V = 5 | no negative cycle, sum of finite distances 28 | no negative cycle, sum of finite distances 28 | 0.000303 | Pass |
| fw_negative_cycle.txt | Adjacency matrix | V = 3 | negative cycle detected | negative cycle detected | 0.000144 | Pass |
| fw_10.txt | Adjacency matrix (same graph as bf_10) | V = 10 | no negative cycle, sum of finite distances 1870 | no negative cycle, sum of finite distances 1870 | 0.001316 | Pass |
| fw_100.txt | Adjacency matrix (same graph as bf_100) | V = 100 | no negative cycle, sum of finite distances 316152 | no negative cycle, sum of finite distances 316152 | 0.382366 | Pass |
| fw_500.txt | Adjacency matrix, 10% density | V = 500 | no negative cycle, sum of finite distances 1309057 | no negative cycle, sum of finite distances 1309057 | 81.113452 | Pass |
| fw_1000.txt | Adjacency matrix, 10% density | V = 1000 | no negative cycle, sum of finite distances 4091907 | no negative cycle, sum of finite distances 4091907 | 728.920537 | Pass |
| fw_2000.txt | Adjacency matrix, 10% density | V = 2000 | no negative cycle, sum of finite distances 13890015 | no negative cycle, sum of finite distances 13890015 | 7366.927094 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/floyd_warshall.md`.

## Complexity
Time O(V^3). Space O(V^2).

## References
- Princeton Algorithms, Section 4.4 - Shortest Paths: https://algs4.cs.princeton.edu/44sp/
- Floyd-Warshall algorithm (dynamic programming over intermediate vertices).
