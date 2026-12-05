// Cross-check of Bellman-Ford against Floyd-Warshall.
//   cross_check <bellman_ford_graph_file> <floyd_warshall_matrix_file>
// Runs Bellman-Ford from every vertex and compares each result with the
// matching row of the Floyd-Warshall distance matrix.
#include <iostream>

#include "bellman_ford.hpp"
#include "floyd_warshall.hpp"
#include "io_utils.hpp"

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: cross_check <bellman_ford_graph_file> <floyd_warshall_matrix_file>\n";
        return 1;
    }
    try {
        GraphFile gf = read_graph_file(argv[1], GraphMode::Directed, true, false);
        CSRGraph g = adjlist_to_csr(gf.adj, true);

        int n = 0;
        std::vector<long long> dist = read_fw_matrix(argv[2], n);
        if (n != g.V) throw InputError("The two files have a different number of vertices");

        bool negative = floyd_warshall(dist, n);
        if (negative) {
            std::cout << "Floyd-Warshall found a negative cycle; nothing to compare\n";
            return 0;
        }

        int mismatches = 0;
        for (int s = 0; s < n; ++s) {
            BellmanFordResult r = bellman_ford(g, s);
            if (r.negative_cycle) {
                ++mismatches;
                continue;
            }
            for (int v = 0; v < n; ++v) {
                long long a = r.dist[v] >= BF_INF ? FW_INF : r.dist[v];
                long long b = dist[static_cast<std::size_t>(s) * n + v];
                if (a != b) ++mismatches;
            }
        }
        std::cout << "Vertices checked: " << n << " sources x " << n << " targets\n";
        std::cout << "Mismatches: " << mismatches << "\n";
        std::cout << "Cross-check: " << (mismatches == 0 ? "PASS" : "FAIL") << "\n";
        return mismatches == 0 ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
