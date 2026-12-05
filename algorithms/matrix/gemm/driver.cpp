#include <iostream>

#include "driver_utils.hpp"
#include "gemm.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void print_matrix(const Matrix& m) {
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            if (j) std::cout << ' ';
            std::cout << m.at(i, j);
        }
        std::cout << '\n';
    }
}

static void read_matrix(TokenReader& in, Matrix& m, const char* name) {
    for (long long& x : m.a) x = in.next_int(name);
}

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    int block_size = 64;
    if (!opt.args.empty()) {
        long long b = parse_int(opt.args[0], "block size");
        if (b <= 0) throw InputError("Block size must be positive");
        block_size = static_cast<int>(b);
    }

    TokenReader in(path);
    long long M = in.next_int("M"), K = in.next_int("K"), N = in.next_int("N");
    if (M <= 0 || K <= 0 || N <= 0) throw InputError("M, K and N must be positive");

    Matrix A(static_cast<int>(M), static_cast<int>(K));
    Matrix B(static_cast<int>(K), static_cast<int>(N));
    read_matrix(in, A, "matrix A");
    read_matrix(in, B, "matrix B");
    Matrix C1(A.rows, B.cols), C2(A.rows, B.cols);

    double t_simple = time_ms([&] { gemm_simple(A, B, C1); }, opt.runs);
    double t_block = time_ms([&] { gemm_blocking(A, B, C2, block_size); }, opt.runs);

    std::cout << "Dimensions: A " << M << " x " << K << ", B " << K << " x " << N << "\n\n";

    std::cout << "Algorithm: GEMM Simple\nResult matrix:\n";
    print_matrix(C1);
    print_time(t_simple, opt.runs);

    std::cout << "\nAlgorithm: GEMM Blocking\nBlock size: " << block_size << "\nResult matrix:\n";
    print_matrix(C2);
    print_time(t_block, opt.runs);

    std::cout << "\nResults match: " << (C1.a == C2.a ? "yes" : "no") << "\n";
}

int main(int argc, char** argv) {
    return run_driver(argc, argv, " [block_size]", run_one);
}
