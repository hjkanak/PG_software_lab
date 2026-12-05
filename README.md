# PG Software Lab

A collection of algorithm implementations in C++, grouped by topic: matrix operations, graph
algorithms, optimization, and machine learning. Every algorithm has a core implementation, a
driver that reads one input file and times the algorithm, test files, and its own README.

## Implemented Algorithms

| Topic | Algorithm | Folder |
|---|---|---|
| Matrix | GEMM (simple and blocking) | [algorithms/matrix/gemm](algorithms/matrix/gemm) |
| Graph traversal | BFS | [algorithms/graph/bfs](algorithms/graph/bfs) |
| Graph traversal | DFS | [algorithms/graph/dfs](algorithms/graph/dfs) |
| Shortest paths | SSSP with positive weights (Dijkstra) | [algorithms/graph/sssp](algorithms/graph/sssp) |
| Shortest paths | Bellman-Ford | [algorithms/graph/bellman_ford](algorithms/graph/bellman_ford) |
| Shortest paths | Floyd-Warshall | [algorithms/graph/floyd_warshall](algorithms/graph/floyd_warshall) |
| Graph analytics | Triangle Counting | [algorithms/graph/triangle_counting](algorithms/graph/triangle_counting) |
| Graph analytics | Betweenness Centrality (Brandes) | [algorithms/graph/betweenness](algorithms/graph/betweenness) |
| Graph analytics | Connected Components | [algorithms/graph/connected_components](algorithms/graph/connected_components) |
| Graph analytics | Vertex Coloring (Welsh-Powell) | [algorithms/graph/coloring](algorithms/graph/coloring) |
| Graph analytics | PageRank | [algorithms/graph/pagerank](algorithms/graph/pagerank) |
| Spanning tree | MST: Kruskal and Prim | [algorithms/graph/mst](algorithms/graph/mst) |
| Flow | Max-flow / Min-cut (Dinic) | [algorithms/graph/maxflow](algorithms/graph/maxflow) |
| Optimization | Gradient Descent (polynomials, degree 2 to 10) | [algorithms/optimization/gradient_descent](algorithms/optimization/gradient_descent) |
| Machine learning | K-Means Clustering | [algorithms/ml/kmeans](algorithms/ml/kmeans) |
| Machine learning | FastMap | [algorithms/ml/fastmap](algorithms/ml/fastmap) |

## Language and Environment
- C++17, built with `g++` (developed with GCC 13.3) and GNU Make
- Compiler flags: `-std=c++17 -O2 -Wall -Wextra`
- Linux or any environment with `g++` 9 or newer, `make` and `bash`
- Python is not needed

## Directory Structure
```
PG_software_lab/
├── README.md
├── Makefile
├── common/                  shared code: timer, input reading and validation, CSR conversion, driver helper
├── algorithms/
│   ├── matrix/gemm/
│   ├── graph/               bfs, dfs, sssp, bellman_ford, floyd_warshall, triangle_counting,
│   │                        betweenness, connected_components, mst, maxflow, coloring, pagerank
│   ├── optimization/gradient_descent/
│   └── ml/                  kmeans, fastmap
├── wrapper/                 menu program for compiling and running everything
├── tools/                   test generators, test and result scripts
└── results/                 result tables written by tools/save_results.sh
```
Every algorithm folder has the same layout:
```
<algorithm>/
├── <algorithm>.hpp / .cpp   core algorithm
├── driver.cpp               reads the input, builds the data structure, times the algorithm, prints
├── tests/                   test_*.txt inputs (one test case per file), tests/expected/ expected outputs
└── README.md                objective, approach, formats, test table, complexity, references
```

## Build
```bash
make              # everything: all algorithms, generators, cross-check tool, wrapper
make bfs          # a single algorithm (executable: build/bfs)
make algorithms   # only the algorithm executables
make clean
```

## Using a Driver
```bash
./build/<algorithm> <test_file> [options]
./build/<algorithm> --all <tests_directory> [options]
```
Options: `--runs N` averages the algorithm time over N runs. `gemm` takes an optional block size and
`mst` takes `kruskal`, `prim` or `both`. An invalid or missing file produces a clear error message.

## Common Wrapper
```bash
make wrapper
./build/wrapper        # run from the repository root
```
The menu lists the algorithms, compiles one or all of them, runs one test file, runs all test files
of one algorithm, or runs all test files of all algorithms. Missing sources, test files and
executables are reported with an error message.

## Test Data
The repository contains the small and medium test inputs. The very large ones (50,000 and 100,000
vertices, `fw_1000`, `fw_2000`, `fm_03`, `fm_04`, `km_04`) are generated on demand:
```bash
tools/generate_tests.sh            # every required size
tools/generate_tests.sh medium     # without the very large files
```
The generators in `tools/generators` (`gen_graph`, `gen_matrix`, `gen_points`, `gen_distance`) use fixed
seeds, so the files are reproducible.

## Running Tests and Recording Results
```bash
tools/run_tests.sh bfs            # Markdown table for one algorithm
tools/run_all_tests.sh            # tables for every algorithm
tools/save_results.sh             # writes results/<algorithm>.md with machine and compiler details
tools/cross_check.sh              # Bellman-Ford against Floyd-Warshall
```
A test passes when the driver finishes successfully and, where `tests/expected/<test>.out` exists, prints
the same output apart from the timing line.

## Results
All 16 algorithms were run on every test file, including the largest required sizes. Every test completed.

- Machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic
- Compiler: g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0, flags `-std=c++17 -O2 -Wall -Wextra`
- Time: average of 5 runs of the algorithm call only, in milliseconds

| Algorithm | Largest input | Time (ms) |
|---|---|---|
| GEMM | 500 x 500 x 500 | 57.461726 (Simple) / 53.953450 (Blocking) |
| BFS | V = 100,000, E = 300,000 | 2.884697 |
| DFS | V = 100,000, E = 300,000 | 6.054134 |
| SSSP (Dijkstra) | V = 100,000, E = 300,000 | 27.707125 |
| Bellman-Ford | V = 100,000, E = 300,000 | 14.280522 |
| Floyd-Warshall | V = 2,000 | 7366.927094 |
| Triangle Counting | V = 100,000, E = 300,000 | 14.659590 |
| Betweenness Centrality | V = 10,000, E = 30,000 | 6410.887440 |
| Connected Components | V = 100,000, E = 100,000 | 2.284432 |
| MST | V = 100,000, E = 300,000 | 28.518797 (Kruskal) / 63.684951 (Prim) |
| Max-flow / Min-cut | V = 50,000, E = 200,000 | 48.490796 |
| Vertex Coloring | V = 100,000, E = 300,000 | 6.600977 |
| PageRank | V = 50,000, E = 200,000 | 9.326150 |
| Gradient Descent | degree 10 | 0.040963 |
| K-Means | N = 100,000, D = 5, K = 10 | 715.289352 |
| FastMap | N = 10,000, k = 3 | 0.430832 |

The tables for every test file are in each algorithm's README and in `results/`.

## Conventions
- **Input files:** one test case per file. Vertices are numbered 0 to V-1. Graphs are stored as adjacency lists and converted to CSR by `common/csr_graph` before the algorithm runs. Floyd-Warshall, K-Means, FastMap, GEMM and Gradient Descent read their data directly.
- **Undirected graphs** list every edge in both endpoint lists, and `E` counts each edge once. **Directed graphs** list only outgoing edges.
- **Timing:** only the algorithm call is timed with `std::chrono::steady_clock` and reported in milliseconds. File reading, parsing, validation, CSR conversion, printing and the result checks are outside the timer.
- **Output:** the result is printed first and the line `Execution time: <value> ms` marks the timing.
- **Large inputs:** if a run does not finish on a machine (out of memory, excessive time), the observed behavior is recorded in the result table instead of being omitted.
