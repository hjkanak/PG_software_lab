# Max-flow / Min-cut (Dinic)

## Objective
Compute the maximum s-t flow of a directed capacity graph and extract one minimum cut.

## Algorithm / Approach
- Dinic's algorithm: a BFS builds the level graph, then a blocking flow is found with an iterative DFS and current-arc pointers (no recursion).
- The residual network (forward and reverse edges) is built from the CSR inside the timed call, as required.
- The minimum cut is the set of vertices still reachable from the source in the final residual graph; the cut edges and the cut capacity are extracted inside the timed call.
- The driver also reports whether the maximum flow equals the cut capacity.

## Input Format
```
V E
u0 degree neighbor1 capacity1 neighbor2 capacity2 ...
...
SOURCE s
SINK t
```
Only outgoing edges are listed; reverse residual edges are created internally.

## Output Format
```
Algorithm: Maxflow-Mincut
Source: 0
Sink: 5
Maximum flow: 23
Minimum cut capacity: 23
Source side: 0 1 2 4
Sink side: 3 5
Cut edges:
1 3 12
...
Execution time: <value> ms
Max flow equals min cut: yes
```

## File Structure
| File | Purpose |
|---|---|
| `maxflow.hpp / maxflow.cpp` | `max_flow_min_cut(const CSRGraph&, int s, int t)` |
| `driver.cpp` | reads the file, converts to CSR, times the algorithm, prints |
| `tests/` | test inputs, `tests/expected/` expected outputs |

## Compilation and Execution
```bash
make maxflow
./build/maxflow algorithms/graph/maxflow/tests/maxflow_10.txt
./build/maxflow --all algorithms/graph/maxflow/tests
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
| maxflow_example.txt | Directed capacity adjacency list | V = 6, E = 10 | max flow 23, min cut capacity 23 | max flow 23, min cut capacity 23 | 0.001001 | Pass |
| maxflow_10.txt | Directed capacity adjacency list (capacities 1..100, source 0, sink V-1) | V = 10, E = 40 | max flow 303, min cut capacity 303 | max flow 303, min cut capacity 303 | 0.002464 | Pass |
| maxflow_100.txt | Directed capacity adjacency list (capacities 1..100, source 0, sink V-1) | V = 100, E = 400 | max flow 349, min cut capacity 349 | max flow 349, min cut capacity 349 | 0.026540 | Pass |
| maxflow_1000.txt | Directed capacity adjacency list (capacities 1..100, source 0, sink V-1) | V = 1000, E = 4000 | max flow 134, min cut capacity 134 | max flow 134, min cut capacity 134 | 0.368467 | Pass |
| maxflow_10000.txt | Directed capacity adjacency list (capacities 1..100, source 0, sink V-1) | V = 10000, E = 40000 | max flow 300, min cut capacity 300 | max flow 300, min cut capacity 300 | 9.070948 | Pass |
| maxflow_50000.txt | Directed capacity adjacency list (capacities 1..100, source 0, sink V-1) | V = 50000, E = 200000 | max flow 181, min cut capacity 181 | max flow 181, min cut capacity 181 | 48.490796 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/maxflow.md`.

## Complexity
Dinic: O(V^2 * E) worst case, much faster on sparse graphs in practice. Space O(V + E).

## References
- MIT OpenCourseWare 6.046J, Max Flow, Min Cut: https://ocw.mit.edu/courses/6-046j-design-and-analysis-of-algorithms-spring-2015/resources/lecture-13-incremental-improvement-max-flow-min-cut/
