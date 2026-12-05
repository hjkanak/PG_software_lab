# Connected Components

## Objective
Assign every vertex of an undirected graph (including isolated vertices) to exactly one component.

## Algorithm / Approach
- Vertices are scanned in order 0, 1, 2, ... and a BFS labels the whole component of every unlabelled vertex.
- Component ids start at 0 and follow the order in which components are first discovered.

## Input Format
Same undirected adjacency-list format as Triangle Counting. Isolated vertices are written `u 0`.

## Output Format
```
Algorithm: Connected Components
Number of components: 4
Vertex Component
0 0
...
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `connected_components.hpp / connected_components.cpp` | `connected_components(const CSRGraph&)` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make connected_components
./build/connected_components algorithms/graph/connected_components/tests/cc_10.txt
./build/connected_components --all algorithms/graph/connected_components/tests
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
| cc_example.txt | Unweighted undirected adjacency list | V = 8, E = 4 | 4 components, largest has 4 vertices | 4 components, largest has 4 vertices | 0.000184 | Pass |
| cc_10.txt | Unweighted undirected adjacency list (random, not connected) | V = 10, E = 10 | 1 components, largest has 10 vertices | 1 components, largest has 10 vertices | 0.000175 | Pass |
| cc_100.txt | Unweighted undirected adjacency list (random, not connected) | V = 100, E = 100 | 14 components, largest has 80 vertices | 14 components, largest has 80 vertices | 0.000809 | Pass |
| cc_10000.txt | Unweighted undirected adjacency list (random, not connected) | V = 10000, E = 10000 | 1614 components, largest has 7970 vertices | 1614 components, largest has 7970 vertices | 0.153147 | Pass |
| cc_50000.txt | Unweighted undirected adjacency list (random, not connected) | V = 50000, E = 50000 | 7987 components, largest has 39987 vertices | 7987 components, largest has 39987 vertices | 0.849716 | Pass |
| cc_100000.txt | Unweighted undirected adjacency list (random, not connected) | V = 100000, E = 100000 | 16184 components, largest has 79697 vertices | 16184 components, largest has 79697 vertices | 2.284432 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/connected_components.md`.

## Complexity
Time O(V + E). Space O(V).

## References
- Princeton Algorithms, Section 4.1 - Undirected Graphs: https://algs4.cs.princeton.edu/41graph/
