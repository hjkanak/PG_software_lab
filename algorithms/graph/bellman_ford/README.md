# Bellman-Ford - Single-Source Shortest Path with Negative Weights

## Objective
Compute shortest distances from a source on a directed graph that may contain negative edge weights, and detect a reachable negative-weight cycle.

## Algorithm / Approach
- Relax every edge, up to V-1 passes. A pass that changes nothing ends the loop early, because the distances are then final.
- If the V-1 passes all changed something, one extra pass checks whether an edge can still be relaxed. If so, a negative cycle is reachable and `Negative cycle: true` is printed without a distance table.
- Unreachable vertices are printed as `INF`.

## Input Format
```
V E
u0 degree neighbor1 weight1 neighbor2 weight2 ...
...
SOURCE s
```
Directed graph, only outgoing edges are listed. Weights may be negative.

## Output Format
```
Algorithm: Bellman-Ford
Source: 0
Vertex Distance
0 0
...
Negative cycle: none
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `bellman_ford.hpp / bellman_ford.cpp` | `bellman_ford(const CSRGraph&, int source)` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make bellman_ford
./build/bellman_ford algorithms/graph/bellman_ford/tests/bf_10.txt
./build/bellman_ford --all algorithms/graph/bellman_ford/tests
tools/cross_check.sh        # compare with Floyd-Warshall (V = 10 and 100)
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
| bf_example.txt | Directed weighted adjacency list | V = 5, E = 10 | no negative cycle, max distance 7 | no negative cycle, max distance 7 | 0.000197 | Pass |
| bf_10.txt | Directed weighted adjacency list, negative edges, no negative cycle | V = 10, E = 30 | no negative cycle, max distance 30 | no negative cycle, max distance 30 | 0.000301 | Pass |
| bf_100.txt | Directed weighted adjacency list, negative edges, no negative cycle | V = 100, E = 300 | no negative cycle, max distance 62 | no negative cycle, max distance 62 | 0.002174 | Pass |
| bf_10000.txt | Directed weighted adjacency list, negative edges, no negative cycle | V = 10000, E = 30000 | no negative cycle, max distance 117 | no negative cycle, max distance 117 | 1.212296 | Pass |
| bf_50000.txt | Directed weighted adjacency list, negative edges, no negative cycle | V = 50000, E = 150000 | no negative cycle, max distance 132 | no negative cycle, max distance 132 | 9.015819 | Pass |
| bf_100000.txt | Directed weighted adjacency list, negative edges, no negative cycle | V = 100000, E = 300000 | no negative cycle, max distance 137 | no negative cycle, max distance 137 | 14.280522 | Pass |
| bf_negative_cycle.txt | Directed weighted adjacency list | V = 3, E = 3 | negative cycle detected | negative cycle detected | 0.000088 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/bellman_ford.md`.

## Complexity
Time O(V * E) worst case. Space O(V).

## Cross-check with Floyd-Warshall
`bf_10.txt` / `fw_10.txt` and `bf_100.txt` / `fw_100.txt` describe the same graphs. `tools/cross_check.sh`
runs Bellman-Ford from every vertex and compares each result with the matching row of the
Floyd-Warshall matrix. Result: 0 mismatches for V = 10 and V = 100.

## References
- Princeton Algorithms, Section 4.4 - Shortest Paths: https://algs4.cs.princeton.edu/44sp/
