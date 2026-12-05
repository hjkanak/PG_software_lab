#include "coloring.hpp"

#include <algorithm>
#include <numeric>

ColoringResult greedy_coloring(const CSRGraph& g) {
    ColoringResult res;
    res.color.assign(g.V, -1);

    // Welsh-Powell order: highest degree first (ties: smaller vertex id first).
    std::vector<int> order(g.V);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(),
                     [&](int a, int b) { return g.degree(a) > g.degree(b); });

    // last_seen[c] == u means color c is used by a neighbour of the current vertex u.
    std::vector<int> last_seen(g.V + 1, -1);

    for (int u : order) {
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            int c = res.color[g.col_idx[i]];
            if (c >= 0) last_seen[c] = u;
        }
        int c = 0;
        while (last_seen[c] == u) ++c;  // smallest color not used by a neighbour
        res.color[u] = c;
        res.colors_used = std::max(res.colors_used, c + 1);
    }
    return res;
}

bool is_valid_coloring(const CSRGraph& g, const std::vector<int>& color) {
    for (int u = 0; u < g.V; ++u) {
        if (color[u] < 0) return false;
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i)
            if (color[g.col_idx[i]] == color[u]) return false;
    }
    return true;
}
