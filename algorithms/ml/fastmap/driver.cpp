#include <cmath>
#include <iomanip>
#include <iostream>

#include "driver_utils.hpp"
#include "fastmap.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);

    TokenReader in(path);
    long long n = in.next_int("N"), k = in.next_int("K");
    if (n <= 0) throw InputError("N must be positive");
    if (k <= 0 || k >= n) throw InputError("Target dimensionality k must satisfy 0 < k < N");

    std::vector<double> dist(static_cast<std::size_t>(n) * n);
    for (double& x : dist) x = in.next_double("distance");

    // Validate the matrix: zero diagonal, non-negative, symmetric.
    for (long long i = 0; i < n; ++i) {
        if (dist[i * n + i] != 0.0)
            throw InputError("Diagonal entry (" + std::to_string(i) + "," + std::to_string(i) +
                             ") must be 0");
        for (long long j = i + 1; j < n; ++j) {
            double a = dist[i * n + j], b = dist[j * n + i];
            if (a < 0.0 || b < 0.0)
                throw InputError("Negative distance at (" + std::to_string(i) + "," +
                                 std::to_string(j) + ")");
            if (std::fabs(a - b) > 1e-9 * (1.0 + std::fabs(a)))
                throw InputError("Matrix is not symmetric at (" + std::to_string(i) + "," +
                                 std::to_string(j) + ")");
        }
    }
    std::string extra;
    if (in.try_next(extra)) throw InputError("Extra data after the distance matrix (matrix is not N x N)");

    int N = static_cast<int>(n), K = static_cast<int>(k);
    FastMapResult res;
    double ms = time_ms([&] { res = fastmap(dist, N, K); }, opt.runs);

    std::cout << "Algorithm: FastMap\nTarget dimensions: " << K << "\nPivots per dimension:\n";
    for (int d = 0; d < K; ++d)
        std::cout << "Dim " << d + 1 << ": " << res.pivots[d].first << ' ' << res.pivots[d].second << '\n';
    std::cout << "Object coordinates:\n" << std::fixed << std::setprecision(6);
    for (int i = 0; i < N; ++i) {
        std::cout << i << ":";
        for (int d = 0; d < K; ++d) std::cout << ' ' << res.coords[static_cast<std::size_t>(i) * K + d];
        std::cout << '\n';
    }
    print_time(ms, opt.runs);

    // The error statistic is computed after the timer has stopped.
    std::cout << "Average distance error: " << fastmap_average_error(dist, N, K, res.coords) << "\n";
    std::cout << "Pivot strategy: random start (seed 42), farthest object, repeated twice\n";
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
