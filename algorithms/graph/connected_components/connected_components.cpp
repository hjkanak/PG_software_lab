#include "connected_components.hpp"

ComponentsResult connected_components(const CSRGraph& g) {
    ComponentsResult res;
    res.id.assign(g.V, -1);
    std::vector<int> queue(g.V);

    for (int start = 0; start < g.V; ++start) {
        if (res.id[start] != -1) continue;

        // BFS over the whole component of 'start'.
        int head = 0, tail = 0;
        queue[tail++] = start;
        res.id[start] = res.count;
        while (head < tail) {
            int u = queue[head++];
            for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
                int v = g.col_idx[i];
                if (res.id[v] == -1) {
                    res.id[v] = res.count;
                    queue[tail++] = v;
                }
            }
        }
        ++res.count;
    }
    return res;
}
