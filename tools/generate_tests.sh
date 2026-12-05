#!/usr/bin/env bash
# Generates the sized test files of every algorithm.
# Usage: tools/generate_tests.sh [all|medium]
#   all     every required size (default)
#   medium  skips the very large files (50,000+ vertices, fw 1000/2000, fm 10000, km 100000)
set -euo pipefail
cd "$(dirname "$0")/.."

MODE="${1:-all}"
make tools >/dev/null

G=build/tools/gen_graph
A=algorithms

mkdir -p $A/matrix/gemm/tests $A/graph/{bfs,dfs,sssp,bellman_ford,floyd_warshall,triangle_counting,betweenness,connected_components,mst,maxflow,coloring,pagerank}/tests \
         $A/optimization/gradient_descent/tests $A/ml/{kmeans,fastmap}/tests

big() { [[ "$MODE" == "all" ]]; }

# ---- GEMM: M K N
build/tools/gen_matrix 10 10 10    $A/matrix/gemm/tests/gemm_test_02.txt 1
build/tools/gen_matrix 100 100 100 $A/matrix/gemm/tests/gemm_test_03.txt 2
build/tools/gen_matrix 300 200 250 $A/matrix/gemm/tests/gemm_test_04.txt 3
build/tools/gen_matrix 500 500 500 $A/matrix/gemm/tests/gemm_test_05.txt 4

# ---- Graph algorithms with the standard sizes
sizes=(10 100 10000)
big && sizes+=(50000 100000)

for V in "${sizes[@]}"; do
  E=$((3 * V))
  $G $V $E $A/graph/bfs/tests/bfs_$V.txt --connected --tail "SOURCE 0" --seed 11
  $G $V $E $A/graph/dfs/tests/dfs_$V.txt --connected --tail "SOURCE 0" --seed 12
  $G $V $E $A/graph/sssp/tests/sssp_$V.txt --connected --weights 1 100 --tail "SOURCE 0" --seed 13
  $G $V $E $A/graph/bellman_ford/tests/bf_$V.txt --directed --connected --weights 1 20 --negative 30 --tail "SOURCE 0" --seed 14
  $G $V $E $A/graph/triangle_counting/tests/tc_$V.txt --seed 15
  $G $V $V $A/graph/connected_components/tests/cc_$V.txt --seed 16
  $G $V $E $A/graph/mst/tests/mst_$V.txt --connected --weights -100 1000 --seed 17
  $G $V $E $A/graph/coloring/tests/color_$V.txt --seed 18
done

# ---- Floyd-Warshall (dense matrices). fw_10 / fw_100 describe the same graphs as bf_10 / bf_100.
build/tools/gen_graph 10 30   $A/graph/floyd_warshall/tests/fw_10.txt  --directed --connected --weights 1 20 --negative 30 --format matrix --seed 14
build/tools/gen_graph 100 300 $A/graph/floyd_warshall/tests/fw_100.txt --directed --connected --weights 1 20 --negative 30 --format matrix --seed 14
for V in 500 1000 2000; do
  if [[ $V -ge 1000 ]] && ! big; then continue; fi
  $G $V $((V * V / 10)) $A/graph/floyd_warshall/tests/fw_$V.txt --directed --connected --weights 1 20 --negative 30 --format matrix --seed 19
done

# ---- Betweenness centrality (reduced sizes)
for V in 10 100 1000 5000 10000; do
  $G $V $((3 * V)) $A/graph/betweenness/tests/bc_$V.txt --connected --seed 20
done

# ---- PageRank and Max-flow
psizes=(10 100 1000 10000)
big && psizes+=(50000)
for V in "${psizes[@]}"; do
  $G $V $((4 * V)) $A/graph/pagerank/tests/pagerank_$V.txt --directed --seed 21 \
     --tail "DAMPING 0.85" --tail "TOLERANCE 0.000001" --tail "MAX_ITERATIONS 100"
  $G $V $((4 * V)) $A/graph/maxflow/tests/maxflow_$V.txt --directed --connected --weights 1 100 --seed 22 \
     --tail "SOURCE 0" --tail "SINK $((V - 1))"
done

# ---- Gradient descent (the exact functions of the assignment)
GD=$A/optimization/gradient_descent/tests
cat > $GD/gd_01.txt << 'T'
DEGREE 2
COEFFICIENTS 9 -6 1
INITIAL_X 0
LEARNING_RATE 0.10
TOLERANCE 1e-6
MAX_ITERATIONS 5000
T
cat > $GD/gd_02.txt << 'T'
DEGREE 4
COEFFICIENTS 0 0 2 0 1
INITIAL_X 2
LEARNING_RATE 0.02
TOLERANCE 1e-6
MAX_ITERATIONS 10000
T
cat > $GD/gd_03.txt << 'T'
DEGREE 6
COEFFICIENTS 0 0 1 0 0.5 0 0.1
INITIAL_X 2
LEARNING_RATE 0.02
TOLERANCE 1e-6
MAX_ITERATIONS 20000
T
cat > $GD/gd_04.txt << 'T'
DEGREE 8
COEFFICIENTS 0 0 1 0 0.2 0 0.05 0 0.01
INITIAL_X 2
LEARNING_RATE 0.01
TOLERANCE 1e-8
MAX_ITERATIONS 50000
T
cat > $GD/gd_05.txt << 'T'
DEGREE 10
COEFFICIENTS 0 0 1 0 0.2 0 0.05 0 0.01 0 0.002
INITIAL_X 2
LEARNING_RATE 0.005
TOLERANCE 1e-10
MAX_ITERATIONS 100000
T

# ---- K-Means: N D K
build/tools/gen_points 100 2 3     $A/ml/kmeans/tests/km_01.txt 31
build/tools/gen_points 1000 2 5    $A/ml/kmeans/tests/km_02.txt 32
build/tools/gen_points 10000 5 8   $A/ml/kmeans/tests/km_03.txt 33
big && build/tools/gen_points 100000 5 10 $A/ml/kmeans/tests/km_04.txt 34

# ---- FastMap: N k
build/tools/gen_distance 10 2    $A/ml/fastmap/tests/fm_01.txt 41
build/tools/gen_distance 100 2   $A/ml/fastmap/tests/fm_02.txt 42
build/tools/gen_distance 1000 3  $A/ml/fastmap/tests/fm_03.txt 43
big && build/tools/gen_distance 10000 3 $A/ml/fastmap/tests/fm_04.txt 44

echo "Test files generated (mode: $MODE)."
