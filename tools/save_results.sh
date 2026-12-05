#!/usr/bin/env bash
# Runs every algorithm on all of its test files and stores one Markdown result
# table per algorithm in results/, together with the machine and compiler details.
# Usage: tools/save_results.sh [driver options, e.g. --runs 5]
set -uo pipefail
cd "$(dirname "$0")/.."
make algorithms >/dev/null || exit 1
mkdir -p results

cpu=$(grep -m1 "model name" /proc/cpuinfo 2>/dev/null | cut -d: -f2- | sed 's/^ //')
[[ -z "$cpu" ]] && cpu=$(uname -m)
mem=$(grep -m1 MemTotal /proc/meminfo 2>/dev/null | awk '{printf "%.1f GB", $2/1048576}')
compiler=$(g++ --version | head -n1)
opts="${*:-(single run per test)}"

for d in algorithms/*/*/; do
  name=$(basename "$d")
  {
    echo "# Results: $name"
    echo
    echo "- Date: $(date +%F)"
    echo "- Machine: $cpu, ${mem:-unknown memory}, $(uname -sr)"
    echo "- Compiler: $compiler"
    echo "- Flags: -std=c++17 -O2 -Wall -Wextra"
    echo "- Timing method: std::chrono::steady_clock around the algorithm call only (milliseconds)"
    echo "- Driver options: $opts"
    echo
    tools/run_tests.sh "$name" "$@"
  } > "results/$name.md"
  echo "results/$name.md written"
done
