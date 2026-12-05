# SSSP - Single-Source Shortest Path (Dijkstra)

## Objective
Compute the shortest distance from one source to every vertex on a graph with positive edge weights.

## Algorithm / Approach
- Dijkstra's algorithm with a binary min-heap (`std::priority_queue`).
- Stale heap entries are skipped, unreachable vertices are printed as `INF`.
- The driver rejects zero or negative weights.

## Input Format
```
V E
u0 degree neighbor1 weight1 neighbor2 weight2 ...
...
SOURCE s
```
Weights are positive integers.

## Output Format
```
Algorithm: SSSP
Source: 0
Vertex Distance
0 0
1 3
...
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `sssp.hpp / sssp.cpp` | `dijkstra(const CSRGraph&, int source)` |
| `driver.cpp` | reads the file, converts to CSR, times Dijkstra, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make sssp
./build/sssp algorithms/graph/sssp/tests/sssp_10.txt
./build/sssp --all algorithms/graph/sssp/tests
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
| sssp_example.txt | Positive-weighted adjacency list | V = 5, E = 6 | reached 5/5 vertices, max distance 7 | reached 5/5 vertices, max distance 7 | 0.000329 | Pass |
| sssp_10.txt | Positive-weighted undirected adjacency list (connected, weights 1..100) | V = 10, E = 30 | reached 10/10 vertices, max distance 57 | reached 10/10 vertices, max distance 57 | 0.000558 | Pass |
| sssp_100.txt | Positive-weighted undirected adjacency list (connected, weights 1..100) | V = 100, E = 300 | reached 100/100 vertices, max distance 187 | reached 100/100 vertices, max distance 187 | 0.005435 | Pass |
| sssp_10000.txt | Positive-weighted undirected adjacency list (connected, weights 1..100) | V = 10000, E = 30000 | reached 10000/10000 vertices, max distance 301 | reached 10000/10000 vertices, max distance 301 | 1.977606 | Pass |
| sssp_50000.txt | Positive-weighted undirected adjacency list (connected, weights 1..100) | V = 50000, E = 150000 | reached 50000/50000 vertices, max distance 331 | reached 50000/50000 vertices, max distance 331 | 13.063118 | Pass |
| sssp_100000.txt | Positive-weighted undirected adjacency list (connected, weights 1..100) | V = 100000, E = 300000 | reached 100000/100000 vertices, max distance 348 | reached 100000/100000 vertices, max distance 348 | 27.707125 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/sssp.md`.

## Complexity
Time O((V + E) log V). Space O(V + E).

## References
- Princeton Algorithms, Section 4.4 - Shortest Paths: https://algs4.cs.princeton.edu/44sp/
