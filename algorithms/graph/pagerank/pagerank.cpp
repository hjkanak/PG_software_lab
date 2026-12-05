#include "pagerank.hpp"

#include <cmath>
#include <utility>

PageRankResult pagerank(const CSRGraph& g, double d, double tol, int max_iter) {
    const int N = g.V;
    PageRankResult res;
    std::vector<double> rank(N, 1.0 / N), next(N);

    for (int iter = 1; iter <= max_iter; ++iter) {
        // Rank held by dangling vertices is shared by everybody.
        double dangling = 0.0;
        for (int u = 0; u < N; ++u)
            if (g.degree(u) == 0) dangling += rank[u];

        const double base = (1.0 - d) / N + d * dangling / N;
        for (int v = 0; v < N; ++v) next[v] = base;

        // Every vertex sends d * rank / outdegree along each outgoing edge.
        for (int u = 0; u < N; ++u) {
            int deg = g.degree(u);
            if (deg == 0) continue;
            double share = d * rank[u] / deg;
            for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) next[g.col_idx[i]] += share;
        }

        double change = 0.0;
        for (int v = 0; v < N; ++v) change += std::fabs(next[v] - rank[v]);

        std::swap(rank, next);
        res.iterations = iter;
        if (change <= tol) {
            res.converged = true;
            break;
        }
    }
    res.rank = std::move(rank);
    return res;
}
