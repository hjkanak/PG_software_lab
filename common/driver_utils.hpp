#pragma once

#include <functional>
#include <string>
#include <vector>

// Command line shared by every driver:
//   <program> <test_file> [options]
//   <program> --all <tests_dir> [options]
// run_one is called once per test file; errors are reported without stopping
// the remaining tests in --all mode.
int run_driver(int argc, char** argv, const std::string& usage_extra,
               const std::function<void(const std::string&, const std::vector<std::string>&)>& run_one);

struct DriverOptions {
    int runs = 1;                    // --runs N: average the time over N runs
    std::vector<std::string> args;   // remaining arguments
};

DriverOptions parse_options(const std::vector<std::string>& opts);

// Prints "Execution time: <ms> ms" (and the run count when averaging).
void print_time(double ms, int runs);
