# PageRank

## Objective
Rank the vertices of a directed graph by the structure of incoming links.

## Algorithm / Approach
- All ranks start at 1/N. Each iteration computes `PR(v) = (1-d)/N + d * sum(PR(u)/outdegree(u))` for all vertices at once from the previous values.
- Dangling vertices (out-degree 0) spread their rank evenly over all vertices, so there is no division by zero and the ranks keep summing to 1.
- Iteration stops when the sum of absolute changes is <= TOLERANCE or MAX_ITERATIONS is reached; `Converged` reports which.
- The graph is stored as CSR of outgoing edges; every vertex pushes its share along its edges.
- If the `E` in the header differs from the number of listed edges, the driver prints a note and uses the listed edges.

## Input Format
```
V E
u0 outdegree neighbor1 neighbor2 ...
...
DAMPING d
TOLERANCE epsilon
MAX_ITERATIONS n
```
`0 < d < 1`, `epsilon > 0`, `n > 0`.

## Output Format
```
Algorithm: PageRank
Damping: 0.85
Vertex ranks:
0 0.201960
...
Sum of ranks: 1.000000
Iterations: 18
Converged: true
Dangling vertices: 0
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `pagerank.hpp / pagerank.cpp` | `pagerank(const CSRGraph&, d, tolerance, max_iterations)` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs |

## Compilation and Execution
```bash
make pagerank
./build/pagerank algorithms/graph/pagerank/tests/pagerank_10.txt
./build/pagerank --all algorithms/graph/pagerank/tests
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
| pagerank_example.txt | Directed adjacency list | V = 4, 5 listed edges | top vertex 2 (rank 0.3869), ranks sum to 1 | top vertex 2 (rank 0.3869), sum 1.000000, 18 iterations, converged | 0.000299 | Pass |
| pagerank_10.txt | Directed adjacency list (random, dangling vertices possible), d = 0.85, tolerance 1e-6 | V = 10, E = 40 | top vertex 3 (rank 0.1380), ranks sum to 1 | top vertex 3 (rank 0.1380), sum 1.000000, 14 iterations, converged | 0.000987 | Pass |
| pagerank_100.txt | Directed adjacency list (random, dangling vertices possible), d = 0.85, tolerance 1e-6 | V = 100, E = 400 | top vertex 24 (rank 0.0286), ranks sum to 1 | top vertex 24 (rank 0.0286), sum 1.000000, 19 iterations, converged | 0.007640 | Pass |
| pagerank_1000.txt | Directed adjacency list (random, dangling vertices possible), d = 0.85, tolerance 1e-6 | V = 1000, E = 4000 | top vertex 992 (rank 0.0037), ranks sum to 1 | top vertex 992 (rank 0.0037), sum 1.000000, 19 iterations, converged | 0.071270 | Pass |
| pagerank_10000.txt | Directed adjacency list (random, dangling vertices possible), d = 0.85, tolerance 1e-6 | V = 10000, E = 40000 | top vertex 2435 (rank 0.0005), ranks sum to 1 | top vertex 2435 (rank 0.0005), sum 1.000000, 19 iterations, converged | 2.481076 | Pass |
| pagerank_50000.txt | Directed adjacency list (random, dangling vertices possible), d = 0.85, tolerance 1e-6 | V = 50000, E = 200000 | top vertex 17190 (rank 0.0001), ranks sum to 1 | top vertex 17190 (rank 0.0001), sum 1.000000, 19 iterations, converged | 9.326150 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/pagerank.md`.

## Complexity
Time O(iterations * (V + E)). Space O(V + E).

## References
- Stanford CS106M, PageRank: https://web.stanford.edu/class/cs106m/meetings/03-pagerank
