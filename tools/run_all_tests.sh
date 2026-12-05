#!/usr/bin/env bash
# Runs the result table of every algorithm.
# Usage: tools/run_all_tests.sh [driver options]
set -uo pipefail
cd "$(dirname "$0")/.."
for d in algorithms/*/*/; do
  name=$(basename "$d")
  echo "## $name"
  echo
  tools/run_tests.sh "$name" "$@"
  echo
done
