# Triangle Counting

## Objective
Count the triangles (three mutually adjacent vertices) of an undirected graph; list them for small graphs.

## Algorithm / Approach
- Every neighbour list is sorted first (inside the timed call).
- For every edge `u < v`, the common neighbours `w > v` of `u` and `v` are found by merging their sorted lists, so each triangle `(u, v, w)` with `u < v < w` is found exactly once. This gives the same answer as the "count at every vertex, divide by 3" approach.
- The triangles are listed when V <= 100.

## Input Format
```
V E
u0 degree neighbor1 neighbor2 ...
...
```
Undirected: every edge appears in both lists, no self-loops, no repeated neighbours (the driver validates this).

## Output Format
```
Algorithm: Triangle Counting
Total triangles: 3
Triangles found:
(0, 1, 2)
...
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `triangle_counting.hpp / triangle_counting.cpp` | `count_triangles(const CSRGraph&, bool collect)` |
| `driver.cpp` | reads the file, converts to CSR, times the count, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make triangle_counting
./build/triangle_counting algorithms/graph/triangle_counting/tests/tc_10.txt
./build/triangle_counting --all algorithms/graph/triangle_counting/tests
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
| tc_example.txt | Unweighted undirected adjacency list | V = 6, E = 8 | 3 triangles | 3 triangles | 0.000371 | Pass |
| tc_10.txt | Unweighted undirected adjacency list | V = 10, E = 30 | 37 triangles | 37 triangles | 0.000761 | Pass |
| tc_100.txt | Unweighted undirected adjacency list | V = 100, E = 300 | 44 triangles | 44 triangles | 0.006466 | Pass |
| tc_10000.txt | Unweighted undirected adjacency list | V = 10000, E = 30000 | 34 triangles | 34 triangles | 1.041531 | Pass |
| tc_50000.txt | Unweighted undirected adjacency list | V = 50000, E = 150000 | 34 triangles | 34 triangles | 5.679697 | Pass |
| tc_100000.txt | Unweighted undirected adjacency list | V = 100000, E = 300000 | 36 triangles | 36 triangles | 14.659590 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/triangle_counting.md`.

## Complexity
Time O(E * d_max) in the worst case (merge of two sorted lists per edge), plus O(E log d_max) for sorting. Space O(V + E).

## References
- Triangle counting with sorted adjacency lists and common-neighbour intersection.
