#pragma once

#include <vector>

#include "csr_graph.hpp"

struct BFSResult {
    std::vector<int> order;  // vertices in the order they were visited
    std::vector<int> dist;   // edge-count distance from source, -1 if unreachable
};

BFSResult bfs(const CSRGraph& g, int source);
