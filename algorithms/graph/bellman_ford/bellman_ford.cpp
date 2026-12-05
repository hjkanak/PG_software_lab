#include "bellman_ford.hpp"

BellmanFordResult bellman_ford(const CSRGraph& g, int source) {
    BellmanFordResult res;
    res.dist.assign(g.V, BF_INF);
    res.dist[source] = 0;

    // Relax every edge, up to V-1 passes. A pass that changes nothing means
    // the distances are final, so we can stop early.
    bool changed = true;
    for (int pass = 1; pass < g.V && changed; ++pass) {
        changed = false;
        for (int u = 0; u < g.V; ++u) {
            if (res.dist[u] == BF_INF) continue;
            for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
                long long nd = res.dist[u] + g.values[i];
                int v = g.col_idx[i];
                if (nd < res.dist[v]) {
                    res.dist[v] = nd;
                    changed = true;
                }
            }
        }
    }

    // Extra pass: if something can still be relaxed, there is a negative cycle.
    if (changed) {
        for (int u = 0; u < g.V && !res.negative_cycle; ++u) {
            if (res.dist[u] == BF_INF) continue;
            for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
                if (res.dist[u] + g.values[i] < res.dist[g.col_idx[i]]) {
                    res.negative_cycle = true;
                    break;
                }
            }
        }
    }
    return res;
}
