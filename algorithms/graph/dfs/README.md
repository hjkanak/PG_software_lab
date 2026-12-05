# DFS - Depth-First Search

## Objective
Produce a valid depth-first traversal from a source vertex.

## Algorithm / Approach
- Iterative DFS with an explicit stack and one "next edge" pointer per vertex, so very deep graphs cannot overflow the call stack.
- A vertex is reported when it is first reached (pre-order). Neighbours are explored in file order, so the result is reproducible.

## Input Format
Same adjacency-list format as BFS (`V E`, one line per vertex, `SOURCE s`).

## Output Format
```
Algorithm: DFS
Source: 0
Traversal: 0 1 3 2 4
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `dfs.hpp / dfs.cpp` | `dfs(const CSRGraph&, int source)` |
| `driver.cpp` | reads the file, converts to CSR, times DFS, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make dfs
./build/dfs algorithms/graph/dfs/tests/dfs_10.txt
./build/dfs --all algorithms/graph/dfs/tests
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
| dfs_example.txt | Unweighted adjacency list | V = 5, E = 5 | visited 5/5 vertices | visited 5/5 vertices | 0.000308 | Pass |
| dfs_10.txt | Unweighted undirected adjacency list (connected) | V = 10, E = 30 | visited 10/10 vertices | visited 10/10 vertices | 0.000486 | Pass |
| dfs_100.txt | Unweighted undirected adjacency list (connected) | V = 100, E = 300 | visited 100/100 vertices | visited 100/100 vertices | 0.002104 | Pass |
| dfs_10000.txt | Unweighted undirected adjacency list (connected) | V = 10000, E = 30000 | visited 10000/10000 vertices | visited 10000/10000 vertices | 0.340848 | Pass |
| dfs_50000.txt | Unweighted undirected adjacency list (connected) | V = 50000, E = 150000 | visited 50000/50000 vertices | visited 50000/50000 vertices | 2.354951 | Pass |
| dfs_100000.txt | Unweighted undirected adjacency list (connected) | V = 100000, E = 300000 | visited 100000/100000 vertices | visited 100000/100000 vertices | 6.054134 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/dfs.md`.

## Complexity
Time O(V + E). Space O(V).

## References
- Princeton Algorithms, Section 4.1 - Undirected Graphs: https://algs4.cs.princeton.edu/41graph/
