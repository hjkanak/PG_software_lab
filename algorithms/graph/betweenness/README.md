# Betweenness Centrality (Brandes)

## Objective
Compute the raw (unnormalised) betweenness centrality of every vertex of an unweighted undirected graph.

## Algorithm / Approach
- Brandes' algorithm: a BFS from every source counts shortest paths (`sigma`); vertices are then processed in reverse BFS order to accumulate dependencies (`delta`).
- Predecessors are recognised by `dist[v] == dist[w] - 1`, so no predecessor lists are stored.
- Every unordered pair is counted once (the sum over all sources is halved). Values are not divided by (V-1)(V-2).

## Input Format
Same undirected adjacency-list format as Triangle Counting.

## Output Format
```
Algorithm: Betweenness Centrality
Vertex Centrality
0 0.00
1 3.00
...
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `betweenness.hpp / betweenness.cpp` | `betweenness_centrality(const CSRGraph&)` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make betweenness
./build/betweenness algorithms/graph/betweenness/tests/bc_10.txt
./build/betweenness --all algorithms/graph/betweenness/tests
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
| bc_example.txt | Unweighted undirected adjacency list (path) | V = 5, E = 4 | max 4.00 at vertex 2 | max 4.00 at vertex 2 | 0.000589 | Pass |
| bc_10.txt | Unweighted undirected adjacency list (connected) | V = 10, E = 30 | max 3.03 at vertex 7 | max 3.03 at vertex 7 | 0.002518 | Pass |
| bc_100.txt | Unweighted undirected adjacency list (connected) | V = 100, E = 300 | max 352.52 at vertex 3 | max 352.52 at vertex 3 | 0.488902 | Pass |
| bc_1000.txt | Unweighted undirected adjacency list (connected) | V = 1000, E = 3000 | max 11639.41 at vertex 10 | max 11639.41 at vertex 10 | 54.612275 | Pass |
| bc_5000.txt | Unweighted undirected adjacency list (connected) | V = 5000, E = 15000 | max 106218.14 at vertex 3 | max 106218.14 at vertex 3 | 1513.424380 | Pass |
| bc_10000.txt | Unweighted undirected adjacency list (connected) | V = 10000, E = 30000 | max 307282.04 at vertex 3 | max 307282.04 at vertex 3 | 6410.887440 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/betweenness.md`.

## Complexity
Time O(V * E). Space O(V + E).

## References
- U. Brandes, "A faster algorithm for betweenness centrality", Journal of Mathematical Sociology, 2001.
