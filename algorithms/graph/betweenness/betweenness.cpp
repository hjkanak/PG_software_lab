#include "betweenness.hpp"

std::vector<double> betweenness_centrality(const CSRGraph& g) {
    const int V = g.V;
    std::vector<double> bc(V, 0.0);

    std::vector<int> dist(V);
    std::vector<double> sigma(V);  // number of shortest paths from the source
    std::vector<double> delta(V);  // dependency of the source on each vertex
    std::vector<int> order;        // BFS order (also the queue)
    order.reserve(V);

    for (int s = 0; s < V; ++s) {
        // --- BFS from s, counting shortest paths ---
        for (int v = 0; v < V; ++v) {
            dist[v] = -1;
            sigma[v] = 0.0;
            delta[v] = 0.0;
        }
        order.clear();
        dist[s] = 0;
        sigma[s] = 1.0;
        order.push_back(s);

        std::size_t head = 0;
        while (head < order.size()) {
            int u = order[head++];
            for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
                int v = g.col_idx[i];
                if (dist[v] < 0) {
                    dist[v] = dist[u] + 1;
                    order.push_back(v);
                }
                if (dist[v] == dist[u] + 1) sigma[v] += sigma[u];
            }
        }

        // --- walk back from the farthest vertices, accumulating dependencies ---
        for (std::size_t k = order.size(); k-- > 0;) {
            int w = order[k];
            for (int i = g.row_ptr[w]; i < g.row_ptr[w + 1]; ++i) {
                int v = g.col_idx[i];
                if (dist[v] == dist[w] - 1)  // v is a predecessor of w
                    delta[v] += (sigma[v] / sigma[w]) * (1.0 + delta[w]);
            }
            if (w != s) bc[w] += delta[w];
        }
    }

    // In an undirected graph every pair was counted from both ends.
    for (int v = 0; v < V; ++v) bc[v] /= 2.0;
    return bc;
}
