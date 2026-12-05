// GEMM input generator: gen_matrix <M> <K> <N> <out_file> [seed]
// Writes two random integer matrices (values 0..9): A is M x K, B is K x N.
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char** argv) {
    if (argc < 5) {
        std::cerr << "Usage: gen_matrix <M> <K> <N> <out_file> [seed]\n";
        return 1;
    }
    long long M = std::atoll(argv[1]), K = std::atoll(argv[2]), N = std::atoll(argv[3]);
    unsigned seed = argc > 5 ? static_cast<unsigned>(std::atoll(argv[5])) : 1;
    if (M <= 0 || K <= 0 || N <= 0) {
        std::cerr << "M, K and N must be positive\n";
        return 1;
    }
    std::FILE* f = std::fopen(argv[4], "w");
    if (!f) {
        std::cerr << "Cannot write " << argv[4] << "\n";
        return 1;
    }
    std::mt19937 rng(seed);
    std::fprintf(f, "%lld %lld %lld\n", M, K, N);
    for (long long i = 0; i < M; ++i) {
        for (long long j = 0; j < K; ++j) std::fprintf(f, j ? " %d" : "%d", static_cast<int>(rng() % 10));
        std::fputc('\n', f);
    }
    for (long long i = 0; i < K; ++i) {
        for (long long j = 0; j < N; ++j) std::fprintf(f, j ? " %d" : "%d", static_cast<int>(rng() % 10));
        std::fputc('\n', f);
    }
    std::fclose(f);
    return 0;
}
