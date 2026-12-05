#include "gemm.hpp"

#include <algorithm>

void gemm_simple(const Matrix& A, const Matrix& B, Matrix& C) {
    const int M = A.rows, K = A.cols, N = B.cols;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            long long sum = 0;
            for (int k = 0; k < K; ++k) sum += A.at(i, k) * B.at(k, j);
            C.at(i, j) = sum;
        }
    }
}

void gemm_blocking(const Matrix& A, const Matrix& B, Matrix& C, int bs) {
    const int M = A.rows, K = A.cols, N = B.cols;
    std::fill(C.a.begin(), C.a.end(), 0);

    for (int ii = 0; ii < M; ii += bs) {
        const int i_end = std::min(ii + bs, M);
        for (int kk = 0; kk < K; kk += bs) {
            const int k_end = std::min(kk + bs, K);
            for (int jj = 0; jj < N; jj += bs) {
                const int j_end = std::min(jj + bs, N);
                // Multiply one tile of A by one tile of B and add into C.
                for (int i = ii; i < i_end; ++i) {
                    for (int k = kk; k < k_end; ++k) {
                        const long long a_ik = A.at(i, k);
                        for (int j = jj; j < j_end; ++j) C.at(i, j) += a_ik * B.at(k, j);
                    }
                }
            }
        }
    }
}
