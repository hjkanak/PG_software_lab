#include "triangle_counting.hpp"

#include <algorithm>

TriangleResult count_triangles(const CSRGraph& g, bool collect) {
    TriangleResult res;

    // Sorted copy of every neighbour list so common neighbours can be found
    // with a fast merge instead of a linear scan per pair.
    std::vector<int> adj = g.col_idx;
    for (int u = 0; u < g.V; ++u)
        std::sort(adj.begin() + g.row_ptr[u], adj.begin() + g.row_ptr[u + 1]);

    for (int u = 0; u < g.V; ++u) {
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            int v = adj[i];
            if (v <= u) continue;  // handle each edge once, with u < v

            // Common neighbours w of u and v with w > v.
            int a = i + 1;  // entries after v in u's list are all > v
            int a_end = g.row_ptr[u + 1];
            int b = static_cast<int>(
                std::upper_bound(adj.begin() + g.row_ptr[v], adj.begin() + g.row_ptr[v + 1], v) -
                adj.begin());
            int b_end = g.row_ptr[v + 1];
            while (a < a_end && b < b_end) {
                if (adj[a] < adj[b]) {
                    ++a;
                } else if (adj[a] > adj[b]) {
                    ++b;
                } else {
                    ++res.count;
                    if (collect) res.triangles.push_back({u, v, adj[a]});
                    ++a;
                    ++b;
                }
            }
        }
    }
    return res;
}
