# common

Code shared by every algorithm.

| File | Purpose |
|---|---|
| `timer.hpp` | `Timer` stopwatch and `time_ms()` helper (average over several runs) |
| `csr_graph.hpp / .cpp` | `AdjList`, `CSRGraph` and `adjlist_to_csr()`, the single adjacency-list to CSR conversion |
| `io_utils.hpp / .cpp` | fast `TokenReader`, adjacency-list file reader with validation (self-loops, degree mismatch, out-of-range ids, symmetric undirected edges), keyword lines |
| `driver_utils.hpp / .cpp` | command line shared by all drivers (`<file>` or `--all <dir>`, `--runs N`) and time printing |
