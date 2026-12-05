#include "dfs.hpp"

// Iterative DFS with an explicit stack, so deep graphs cannot overflow the call stack.
std::vector<int> dfs(const CSRGraph& g, int source) {
    std::vector<int> order;
    order.reserve(g.V);
    std::vector<char> visited(g.V, 0);
    std::vector<int> next_edge(g.V);  // next unexplored edge position of each vertex
    for (int u = 0; u < g.V; ++u) next_edge[u] = g.row_ptr[u];

    std::vector<int> stack;
    stack.push_back(source);
    visited[source] = 1;
    order.push_back(source);

    while (!stack.empty()) {
        int u = stack.back();
        if (next_edge[u] < g.row_ptr[u + 1]) {
            int v = g.col_idx[next_edge[u]++];
            if (!visited[v]) {
                visited[v] = 1;
                order.push_back(v);
                stack.push_back(v);
            }
        } else {
            stack.pop_back();  // all neighbours explored: backtrack
        }
    }
    return order;
}
