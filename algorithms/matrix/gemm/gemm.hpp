#pragma once

#include <vector>

// Dense row-major matrix of integers.
struct Matrix {
    int rows = 0;
    int cols = 0;
    std::vector<long long> a;

    Matrix() = default;
    Matrix(int r, int c) : rows(r), cols(c), a(static_cast<std::size_t>(r) * c, 0) {}

    long long& at(int i, int j) { return a[static_cast<std::size_t>(i) * cols + j]; }
    long long at(int i, int j) const { return a[static_cast<std::size_t>(i) * cols + j]; }
};

// C = A * B with the direct triple loop. C must already be A.rows x B.cols.
void gemm_simple(const Matrix& A, const Matrix& B, Matrix& C);

// C = A * B processed in block_size x block_size tiles for better cache reuse.
void gemm_blocking(const Matrix& A, const Matrix& B, Matrix& C, int block_size);
