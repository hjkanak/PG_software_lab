#include "floyd_warshall.hpp"

#include "io_utils.hpp"

std::vector<long long> read_fw_matrix(const std::string& path, int& n) {
    TokenReader in(path);
    long long v = in.next_int("V");
    if (v <= 0) throw InputError("V must be positive");
    n = static_cast<int>(v);

    std::vector<long long> d(static_cast<std::size_t>(n) * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::string tok = in.next("matrix entry");
            long long x = (tok == "INF") ? FW_INF : parse_int(tok, "matrix entry");
            if (i == j && x != 0)
                throw InputError("Diagonal entry (" + std::to_string(i) + "," + std::to_string(i) +
                                 ") must be 0");
            d[static_cast<std::size_t>(i) * n + j] = x;
        }
    }
    return d;
}

bool floyd_warshall(std::vector<long long>& dist, int n) {
    for (int k = 0; k < n; ++k) {
        const long long* row_k = &dist[static_cast<std::size_t>(k) * n];
        for (int i = 0; i < n; ++i) {
            long long* row_i = &dist[static_cast<std::size_t>(i) * n];
            long long d_ik = row_i[k];
            if (d_ik >= FW_INF) continue;
            for (int j = 0; j < n; ++j) {
                if (row_k[j] >= FW_INF) continue;
                long long nd = d_ik + row_k[j];
                if (nd < -FW_INF) nd = -FW_INF;  // keep values bounded when a negative cycle exists
                if (nd < row_i[j]) row_i[j] = nd;
            }
        }
    }
    for (int i = 0; i < n; ++i)
        if (dist[static_cast<std::size_t>(i) * n + i] < 0) return true;
    return false;
}
