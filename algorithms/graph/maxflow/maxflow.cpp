#include "maxflow.hpp"

#include <algorithm>
#include <climits>

MaxFlowResult max_flow_min_cut(const CSRGraph& g, int s, int t) {
    const int V = g.V;
    const int E = static_cast<int>(g.col_idx.size());

    // Residual network: edge 2*i is the original edge i, edge 2*i+1 is its reverse.
    // Edges of a vertex are chained with head[] / nxt[].
    std::vector<int> head(V, -1), nxt(2 * E), to(2 * E);
    std::vector<long long> cap(2 * E);
    for (int u = 0; u < V; ++u) {
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            int v = g.col_idx[i];
            to[2 * i] = v;
            cap[2 * i] = g.values[i];
            nxt[2 * i] = head[u];
            head[u] = 2 * i;

            to[2 * i + 1] = u;
            cap[2 * i + 1] = 0;
            nxt[2 * i + 1] = head[v];
            head[v] = 2 * i + 1;
        }
    }

    MaxFlowResult res;
    std::vector<int> level(V), it(V), queue(V), path;

    for (;;) {
        // BFS builds the level graph.
        std::fill(level.begin(), level.end(), -1);
        int qh = 0, qt = 0;
        queue[qt++] = s;
        level[s] = 0;
        while (qh < qt) {
            int u = queue[qh++];
            for (int e = head[u]; e != -1; e = nxt[e])
                if (cap[e] > 0 && level[to[e]] < 0) {
                    level[to[e]] = level[u] + 1;
                    queue[qt++] = to[e];
                }
        }
        if (level[t] < 0) break;  // sink unreachable: flow is maximum

        // Blocking flow: repeatedly find a path s -> t in the level graph.
        for (int u = 0; u < V; ++u) it[u] = head[u];
        for (;;) {
            path.clear();
            int u = s;
            while (u != t) {
                bool advanced = false;
                for (int& e = it[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (cap[e] > 0 && level[v] == level[u] + 1) {
                        path.push_back(e);
                        u = v;
                        advanced = true;
                        break;
                    }
                }
                if (!advanced) {
                    if (u == s) break;  // no more paths in this level graph
                    level[u] = -1;      // dead end: remove it and step back
                    int e = path.back();
                    path.pop_back();
                    u = to[e ^ 1];
                    it[u] = nxt[it[u]];
                }
            }
            if (u != t) break;

            long long push = LLONG_MAX;
            for (int e : path) push = std::min(push, cap[e]);
            for (int e : path) {
                cap[e] -= push;
                cap[e ^ 1] += push;
            }
            res.max_flow += push;
        }
    }

    // Min cut: the vertices still reachable from s in the residual graph.
    res.source_side.assign(V, 0);
    int qh = 0, qt = 0;
    queue[qt++] = s;
    res.source_side[s] = 1;
    while (qh < qt) {
        int u = queue[qh++];
        for (int e = head[u]; e != -1; e = nxt[e])
            if (cap[e] > 0 && !res.source_side[to[e]]) {
                res.source_side[to[e]] = 1;
                queue[qt++] = to[e];
            }
    }
    for (int u = 0; u < V; ++u) {
        if (!res.source_side[u]) continue;
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i) {
            if (!res.source_side[g.col_idx[i]]) {
                res.cut_edges.push_back({u, g.col_idx[i], g.values[i]});
                res.cut_capacity += g.values[i];
            }
        }
    }
    return res;
}
