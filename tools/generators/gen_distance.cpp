// FastMap input generator: gen_distance <N> <k> <out_file> [seed]
// Places N objects at random points of a 5-dimensional space and writes the full
// N x N Euclidean distance matrix (a valid metric).
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: gen_distance <N> <k> <out_file> [seed]\n";
        return 1;
    }
    long long N = std::atoll(argv[1]), k = std::atoll(argv[2]);
    unsigned seed = argc > 4 ? static_cast<unsigned>(std::atoll(argv[4])) : 1;
    if (N <= 1 || k <= 0 || k >= N) {
        std::cerr << "Need N > 1 and 0 < k < N\n";
        return 1;
    }
    std::FILE* f = std::fopen(argv[3], "w");
    if (!f) {
        std::cerr << "Cannot write " << argv[3] << "\n";
        return 1;
    }
    const int DIMS = 5;
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> pos(0.0, 100.0);
    std::vector<double> p(static_cast<size_t>(N) * DIMS);
    for (double& x : p) x = pos(rng);

    std::fprintf(f, "%lld %lld\n", N, k);
    std::vector<double> row_cache;
    // Each distance is computed once per ordered pair from the same formula,
    // with the smaller index first, so the matrix is exactly symmetric.
    for (long long i = 0; i < N; ++i) {
        for (long long j = 0; j < N; ++j) {
            double d = 0.0;
            if (i != j) {
                long long a = i < j ? i : j, b = i < j ? j : i;
                for (int t = 0; t < DIMS; ++t) {
                    double diff = p[a * DIMS + t] - p[b * DIMS + t];
                    d += diff * diff;
                }
                d = std::sqrt(d);
            }
            std::fprintf(f, j ? " %.6f" : "%.6f", d);
        }
        std::fputc('\n', f);
    }
    std::fclose(f);
    return 0;
}
