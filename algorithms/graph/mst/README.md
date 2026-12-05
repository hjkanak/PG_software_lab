# Minimum Spanning Tree - Kruskal's and Prim's Algorithms

## Objective
Compute a minimum spanning tree of a connected, weighted, undirected graph with both algorithms on the same input and compare their weights and times.

## Algorithm / Approach
- **Kruskal:** the undirected edges are extracted from the CSR (inside the timed call), sorted by weight, and added when a Disjoint Set Union (path compression, union by size) says they join different components. Stops after V-1 edges.
- **Prim:** starts at vertex 0 and repeatedly takes the cheapest edge to a new vertex from a min-priority queue.
- Weights may be positive, zero or negative. A graph that is not connected is rejected with an error.
- With both algorithms selected the driver also reports whether the total weights are equal.

## Input Format
```
V E
u0 degree neighbor1 weight1 neighbor2 weight2 ...
...
```
Undirected: every edge appears in both lists with the same weight.

## Output Format
```
Algorithm: Kruskal's MST
MST edges:
0 1 2
...
Total MST weight: 16
Execution time: <value> ms

Algorithm: Prim's MST
...
Total weights equal: yes
```

## File Structure
| File | Purpose |
|---|---|
| `mst.hpp / mst.cpp` | `kruskal_mst`, `prim_mst`, DSU |
| `driver.cpp` | reads the file, converts to CSR, times the selected algorithm(s), prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make mst
./build/mst algorithms/graph/mst/tests/mst_10.txt            # both algorithms
./build/mst algorithms/graph/mst/tests/mst_10.txt kruskal    # only Kruskal
./build/mst algorithms/graph/mst/tests/mst_10.txt prim       # only Prim
./build/mst --all algorithms/graph/mst/tests
```

## Timing
Only the algorithm call is timed (`std::chrono::steady_clock`, reported in ms). File reading, parsing,
validation, CSR conversion, printing and the result checks are outside the timer. The algorithm's own
working arrays are allocated inside the call, so they are part of the measured time.
`--runs N` repeats the call N times and reports the average.

## Test Cases and Results

All tests were run on one machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic; compiler g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0; flags `-std=c++17 -O2 -Wall -Wextra`. The time is the average of 5 runs of the algorithm call only, in milliseconds. Every test completed.

| Test File | Input Type | Input Size | Expected Output | Actual Output | Algorithm Time (ms), Kruskal / Prim | Status |
|---|---|---|---|---|---|---|
| mst_example.txt | Weighted undirected adjacency list | V = 5, E = 7 | total weight 16 (Kruskal = Prim) | total weight 16 (Kruskal), 16 (Prim) | 0.000470 (Kruskal) / 0.000308 (Prim) | Pass |
| mst_10.txt | Weighted undirected adjacency list (connected, weights -100..1000) | V = 10, E = 30 | total weight 1618 (Kruskal = Prim) | total weight 1618 (Kruskal), 1618 (Prim) | 0.000772 (Kruskal) / 0.000800 (Prim) | Pass |
| mst_100.txt | Weighted undirected adjacency list (connected, weights -100..1000) | V = 100, E = 300 | total weight 8242 (Kruskal = Prim) | total weight 8242 (Kruskal), 8242 (Prim) | 0.007452 (Kruskal) / 0.008637 (Prim) | Pass |
| mst_10000.txt | Weighted undirected adjacency list (connected, weights -100..1000) | V = 10000, E = 30000 | total weight 1191976 (Kruskal = Prim) | total weight 1191976 (Kruskal), 1191976 (Prim) | 3.518661 (Kruskal) / 6.170433 (Prim) | Pass |
| mst_50000.txt | Weighted undirected adjacency list (connected, weights -100..1000) | V = 50000, E = 150000 | total weight 5849408 (Kruskal = Prim) | total weight 5849408 (Kruskal), 5849408 (Prim) | 14.102878 (Kruskal) / 23.097295 (Prim) | Pass |
| mst_100000.txt | Weighted undirected adjacency list (connected, weights -100..1000) | V = 100000, E = 300000 | total weight 11600005 (Kruskal = Prim) | total weight 11600005 (Kruskal), 11600005 (Prim) | 28.518797 (Kruskal) / 63.684951 (Prim) | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/mst.md`.

## Complexity
Kruskal: O(E log E). Prim with a binary heap: O(E log V). Space O(V + E).

## References
- Princeton Algorithms, Section 4.3 - Minimum Spanning Trees: https://algs4.cs.princeton.edu/43mst/
