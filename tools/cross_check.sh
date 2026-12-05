#!/usr/bin/env bash
# Compares Bellman-Ford (from every source) with Floyd-Warshall on the
# graphs that exist in both formats (10 and 100 vertices).
set -uo pipefail
cd "$(dirname "$0")/.."
make build/tools/cross_check >/dev/null
for v in 10 100; do
  echo "== V = $v =="
  build/tools/cross_check "algorithms/graph/bellman_ford/tests/bf_$v.txt" \
                          "algorithms/graph/floyd_warshall/tests/fw_$v.txt"
done
