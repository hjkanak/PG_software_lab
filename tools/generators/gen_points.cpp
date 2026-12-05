// K-Means input generator: gen_points <N> <D> <K> <out_file> [seed] [max_iter] [tolerance]
// Points are drawn around K random centres (Gaussian noise).
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 5) {
        std::cerr << "Usage: gen_points <N> <D> <K> <out_file> [seed] [max_iter] [tolerance]\n";
        return 1;
    }
    long long N = std::atoll(argv[1]), D = std::atoll(argv[2]), K = std::atoll(argv[3]);
    unsigned seed = argc > 5 ? static_cast<unsigned>(std::atoll(argv[5])) : 1;
    long long max_iter = argc > 6 ? std::atoll(argv[6]) : 300;
    double tol = argc > 7 ? std::atof(argv[7]) : 0.0001;
    if (N <= 0 || D <= 0 || K <= 0 || K > N) {
        std::cerr << "Need N, D, K > 0 and K <= N\n";
        return 1;
    }
    std::FILE* f = std::fopen(argv[4], "w");
    if (!f) {
        std::cerr << "Cannot write " << argv[4] << "\n";
        return 1;
    }
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> centre(0.0, 100.0);
    std::normal_distribution<double> noise(0.0, 6.0);
    std::vector<double> centres(static_cast<size_t>(K) * D);
    for (double& c : centres) c = centre(rng);

    std::fprintf(f, "%lld %lld %lld\n", N, D, K);
    for (long long i = 0; i < N; ++i) {
        long long c = static_cast<long long>(rng() % static_cast<unsigned>(K));
        for (long long j = 0; j < D; ++j)
            std::fprintf(f, j ? " %.4f" : "%.4f", centres[c * D + j] + noise(rng));
        std::fputc('\n', f);
    }
    std::fprintf(f, "MAX_ITERATIONS %lld\nTOLERANCE %g\n", max_iter, tol);
    std::fclose(f);
    return 0;
}
