#include "csr_graph.hpp"

CSRGraph adjlist_to_csr(const AdjList& adj, bool weighted) {
    CSRGraph g;
    g.V = static_cast<int>(adj.size());
    g.weighted = weighted;
    g.row_ptr.assign(g.V + 1, 0);

    for (int u = 0; u < g.V; ++u)
        g.row_ptr[u + 1] = g.row_ptr[u] + static_cast<int>(adj[u].size());

    g.col_idx.resize(g.row_ptr[g.V]);
    if (weighted) g.values.resize(g.row_ptr[g.V]);

    for (int u = 0; u < g.V; ++u) {
        int pos = g.row_ptr[u];
        for (const AdjEntry& e : adj[u]) {
            g.col_idx[pos] = e.to;
            if (weighted) g.values[pos] = e.w;
            ++pos;
        }
    }
    return g;
}
