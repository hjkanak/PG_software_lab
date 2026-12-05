# tools

| Item | Purpose |
|---|---|
| `generators/gen_graph.cpp` | random graphs: directed or undirected, weighted or not, negative-edge option without negative cycles, adjacency list or matrix output, trailing keyword lines |
| `generators/gen_matrix.cpp` | GEMM inputs |
| `generators/gen_points.cpp` | K-Means inputs (Gaussian blobs) |
| `generators/gen_distance.cpp` | FastMap distance matrices |
| `cross_check.cpp` / `cross_check.sh` | Bellman-Ford from every source compared with Floyd-Warshall |
| `generate_tests.sh` | creates all sized test files with fixed seeds |
| `run_tests.sh` / `run_all_tests.sh` | run the tests of one or all algorithms and print Markdown tables |
| `save_results.sh` | writes `results/<algorithm>.md` with machine, compiler and timing details |

Generator usage is printed when a generator is started without arguments.
