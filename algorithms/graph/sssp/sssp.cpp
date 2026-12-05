#include "sssp.hpp"

#include <functional>
#include <queue>
#include <utility>

std::vector<long long> dijkstra(const CSRGraph& g, int source) {
    std::vector<long long> dist(g.V, SSSP_INF);
    using Item = std::pair<long long, int>;  // (distance, vertex)
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        Item top = pq.top();
        pq.pop();
        long long d = top.first;
        int u = top.second;
        if (d > dist[u]) continue;  // stale queue entry

        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            int v = g.col_idx[i];
            long long nd = d + g.values[i];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    return dist;
}
