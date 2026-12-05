#pragma once

#include <vector>

#include "csr_graph.hpp"

constexpr long long BF_INF = (1LL << 60);

struct BellmanFordResult {
    std::vector<long long> dist;  // BF_INF if unreachable
    bool negative_cycle = false;  // a negative cycle is reachable from the source
};

// Single-source shortest paths on a directed graph that may have negative weights.
BellmanFordResult bellman_ford(const CSRGraph& g, int source);
