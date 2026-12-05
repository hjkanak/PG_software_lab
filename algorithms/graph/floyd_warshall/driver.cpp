#include <iostream>

#include "driver_utils.hpp"
#include "floyd_warshall.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);

    int n = 0;
    std::vector<long long> original = read_fw_matrix(path, n);
    std::vector<long long> dist;
    bool negative = false;

    // The algorithm works in place, so every timed run starts from a fresh copy.
    // The copy is done outside the timer.
    double total = 0.0;
    for (int r = 0; r < opt.runs; ++r) {
        dist = original;
        Timer t;
        negative = floyd_warshall(dist, n);
        total += t.elapsed_ms();
    }
    double ms = total / opt.runs;

    std::cout << "Algorithm: Floyd-Warshall\n";
    if (negative) {
        std::cout << "Negative cycle: true\n";
    } else {
        std::cout << "Distance matrix:\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (j) std::cout << ' ';
                long long x = dist[static_cast<std::size_t>(i) * n + j];
                if (x >= FW_INF) std::cout << "INF";
                else std::cout << x;
            }
            std::cout << '\n';
        }
        std::cout << "Negative cycle: none\n";
    }
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
