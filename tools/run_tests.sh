#!/usr/bin/env bash
# Runs every test file of one algorithm and prints a Markdown result table.
# Usage: tools/run_tests.sh <algorithm> [driver options, e.g. --runs 5]
# <algorithm> is the executable name, e.g. bfs, mst, kmeans.
# A test passes when the driver finishes successfully, none of its result checks
# (for example "Valid: No", "Results match: no") fails and, if
# tests/expected/<test>.out exists, the output equals it apart from the timing line.
set -uo pipefail
cd "$(dirname "$0")/.."

name="${1:-}"
if [[ -z "$name" ]]; then
  echo "Usage: tools/run_tests.sh <algorithm> [driver options]" >&2
  exit 1
fi
shift || true

dir=$(ls -d algorithms/*/"$name" 2>/dev/null | head -n1 || true)
if [[ -z "$dir" ]]; then
  echo "Error: unknown algorithm '$name'" >&2
  exit 1
fi
if [[ ! -x "build/$name" ]]; then
  echo "Error: build/$name not found; run 'make $name' first" >&2
  exit 1
fi

echo "| Test File | Input (first line) | Algorithm Time (ms) | Status |"
echo "|---|---|---|---|"

tmp=$(mktemp)
for f in $(ls "$dir"/tests/*.txt 2>/dev/null | sort -V); do
  base=$(basename "$f" .txt)
  "build/$name" "$f" "$@" > "$tmp" 2> "$tmp.err"
  rc=$?
  header=$(head -n1 "$f" | cut -c1-40)
  times=$(grep -h "^Execution time:" "$tmp" | sed -E 's/^Execution time: ([0-9.]+) ms.*/\1/' | paste -sd'/' -)
  [[ -z "$times" ]] && times="-"

  if [[ $rc -ne 0 ]]; then
    status="Error: $(head -n1 "$tmp.err" | cut -c1-60)"
  elif grep -qE "(: no|Valid: No)$" "$tmp"; then
    status="Fail"
  elif [[ -f "$dir/tests/expected/$base.out" ]]; then
    if diff -q <(grep -v "^Execution time:" "$tmp") <(grep -v "^Execution time:" "$dir/tests/expected/$base.out") >/dev/null; then
      status="Pass"
    else
      status="Fail"
    fi
  else
    status="Pass"
  fi
  echo "| $base.txt | $header | $times | $status |"
done
rm -f "$tmp" "$tmp.err"
