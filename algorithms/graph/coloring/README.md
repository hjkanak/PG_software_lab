# Vertex Coloring (Welsh-Powell)

## Objective
Color the vertices of an undirected graph so that no two adjacent vertices share a color, using a greedy heuristic.

## Algorithm / Approach
- Vertex degrees come from the CSR row pointers.
- Vertices are processed by non-increasing degree (Welsh-Powell, ties by smaller id); each gets the smallest color not used by an already-colored neighbour.
- Isolated vertices receive color 0.
- The validity check (no adjacent vertices share a color) runs after the timer has stopped.

## Input Format
Same undirected adjacency-list format as Triangle Counting. Self-loops, repeated neighbours, a wrong degree count and out-of-range ids are rejected.

## Output Format
```
Algorithm: Greedy Vertex Coloring
Vertex colors:
0 2
...
Colors used: 3
Execution time: <value> ms
Valid: Yes
```

## File Structure
| File | Purpose |
|---|---|
| `coloring.hpp / coloring.cpp` | `greedy_coloring`, `is_valid_coloring` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make coloring
./build/coloring algorithms/graph/coloring/tests/color_10.txt
./build/coloring --all algorithms/graph/coloring/tests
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
| color_example.txt | Unweighted undirected adjacency list | V = 5, E = 6 | valid coloring (no adjacent vertices share a color) | valid coloring, 3 colors | 0.000342 | Pass |
| color_10.txt | Unweighted undirected adjacency list | V = 10, E = 30 | valid coloring (no adjacent vertices share a color) | valid coloring, 5 colors | 0.000508 | Pass |
| color_100.txt | Unweighted undirected adjacency list | V = 100, E = 300 | valid coloring (no adjacent vertices share a color) | valid coloring, 5 colors | 0.002898 | Pass |
| color_10000.txt | Unweighted undirected adjacency list | V = 10000, E = 30000 | valid coloring (no adjacent vertices share a color) | valid coloring, 6 colors | 0.691957 | Pass |
| color_50000.txt | Unweighted undirected adjacency list | V = 50000, E = 150000 | valid coloring (no adjacent vertices share a color) | valid coloring, 6 colors | 3.293661 | Pass |
| color_100000.txt | Unweighted undirected adjacency list | V = 100000, E = 300000 | valid coloring (no adjacent vertices share a color) | valid coloring, 6 colors | 6.600977 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/coloring.md`.

## Complexity
Time O(V log V + E). Space O(V).

## References
- Welsh-Powell ordering: https://graphstream-project.org/doc/Algorithms/Welsh-Powell
