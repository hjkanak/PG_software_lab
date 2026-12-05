#pragma once

#include <vector>

#include "csr_graph.hpp"

// Returns the vertices reachable from source in DFS (pre-order) visiting order.
std::vector<int> dfs(const CSRGraph& g, int source);
