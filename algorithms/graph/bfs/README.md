# BFS - Breadth-First Search

## Objective
Visit the vertices level by level from a source vertex and report the traversal order and the minimum edge-count distance to every vertex.

## Algorithm / Approach
- A queue holds the frontier; the visiting-order array is used as the queue, so no extra array is needed.
- `dist[v] = -1` marks an unvisited vertex; unreachable vertices are printed as `INF`.
- Neighbours are taken in the order they appear in the CSR arrays (file order).

## Input Format
```
V E
u0 degree neighbor1 neighbor2 ...
...
u(V-1) degree neighbor1 neighbor2 ...
SOURCE s
```
The graph is read as an adjacency list and converted to CSR before the timer starts. `E` may count each undirected edge once or each listed (directed) edge once.

## Output Format
```
Algorithm: BFS
Source: 0
Traversal: 0 1 2 3 4
Distances:
0 0
1 1
...
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `bfs.hpp / bfs.cpp` | `bfs(const CSRGraph&, int source)` |
| `driver.cpp` | reads the file, converts to CSR, times BFS, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make bfs
./build/bfs algorithms/graph/bfs/tests/bfs_10.txt
./build/bfs --all algorithms/graph/bfs/tests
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
| bfs_example.txt | Unweighted adjacency list | V = 5, E = 5 | reached 5/5 vertices, max distance 2 | reached 5/5 vertices, max distance 2 | 0.000155 | Pass |
| bfs_10.txt | Unweighted undirected adjacency list (connected) | V = 10, E = 30 | reached 10/10 vertices, max distance 2 | reached 10/10 vertices, max distance 2 | 0.000230 | Pass |
| bfs_100.txt | Unweighted undirected adjacency list (connected) | V = 100, E = 300 | reached 100/100 vertices, max distance 4 | reached 100/100 vertices, max distance 4 | 0.001068 | Pass |
| bfs_10000.txt | Unweighted undirected adjacency list (connected) | V = 10000, E = 30000 | reached 10000/10000 vertices, max distance 7 | reached 10000/10000 vertices, max distance 7 | 0.212728 | Pass |
| bfs_50000.txt | Unweighted undirected adjacency list (connected) | V = 50000, E = 150000 | reached 50000/50000 vertices, max distance 8 | reached 50000/50000 vertices, max distance 8 | 1.301161 | Pass |
| bfs_100000.txt | Unweighted undirected adjacency list (connected) | V = 100000, E = 300000 | reached 100000/100000 vertices, max distance 8 | reached 100000/100000 vertices, max distance 8 | 2.884697 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/bfs.md`.

## Complexity
Time O(V + E). Space O(V).

## References
- Princeton Algorithms (Sedgewick and Wayne), Section 4.1 - Undirected Graphs: https://algs4.cs.princeton.edu/41graph/
