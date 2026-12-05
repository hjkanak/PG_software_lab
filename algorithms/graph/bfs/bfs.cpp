#include "bfs.hpp"

BFSResult bfs(const CSRGraph& g, int source) {
    BFSResult res;
    res.dist.assign(g.V, -1);
    res.order.reserve(g.V);

    // res.order doubles as the BFS queue: 'head' is the next vertex to expand.
    res.dist[source] = 0;
    res.order.push_back(source);
    std::size_t head = 0;

    while (head < res.order.size()) {
        int u = res.order[head++];
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            int v = g.col_idx[i];
            if (res.dist[v] == -1) {
                res.dist[v] = res.dist[u] + 1;
                res.order.push_back(v);
            }
        }
    }
    return res;
}
