#include <iomanip>
#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "kmeans.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);

    TokenReader in(path);
    long long n = in.next_int("N"), d = in.next_int("D"), k = in.next_int("K");
    if (n <= 0) throw InputError("N must be positive");
    if (d <= 0) throw InputError("D must be positive");
    if (k <= 0) throw InputError("K must be positive");
    if (k > n) throw InputError("K must not be greater than N");

    std::vector<double> pts(static_cast<std::size_t>(n) * d);
    for (double& x : pts) x = in.next_double("point coordinate");

    // Trailing "MAX_ITERATIONS n" and "TOLERANCE epsilon" lines.
    KMeansParams p;
    p.n = static_cast<int>(n);
    p.d = static_cast<int>(d);
    p.k = static_cast<int>(k);
    bool have_iter = false, have_tol = false;
    std::string key;
    while (in.try_next(key)) {
        if (key == "MAX_ITERATIONS") {
            double v = in.next_double("MAX_ITERATIONS");
            if (v < 1.0) throw InputError("MAX_ITERATIONS must be positive");
            p.max_iterations = static_cast<int>(v);
            have_iter = true;
        } else if (key == "TOLERANCE") {
            p.tolerance = in.next_double("TOLERANCE");
            if (p.tolerance <= 0.0) throw InputError("TOLERANCE must be positive");
            have_tol = true;
        } else {
            throw InputError("Unexpected token after the points: " + key);
        }
    }
    if (!have_iter) throw InputError("Missing line: MAX_ITERATIONS");
    if (!have_tol) throw InputError("Missing line: TOLERANCE");

    KMeansResult res;
    double ms = time_ms([&] { res = kmeans(pts, p); }, opt.runs);

    std::cout << "Algorithm: K-Means Clustering\nN: " << n << "  D: " << d << "\nK: " << k
              << "\nPoint assignments:\n";
    for (int i = 0; i < p.n; ++i) std::cout << i << ' ' << res.assignment[i] << '\n';
    std::cout << "Final centroids:\n" << std::fixed << std::setprecision(6);
    for (int c = 0; c < p.k; ++c) {
        std::cout << c << ":";
        for (int j = 0; j < p.d; ++j) std::cout << ' ' << res.centroids[static_cast<std::size_t>(c) * p.d + j];
        std::cout << '\n';
    }
    std::cout << "WCSS: " << res.wcss << "\nIterations: " << res.iterations
              << "\nConverged: " << (res.converged ? "true" : "false") << "\n";
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
