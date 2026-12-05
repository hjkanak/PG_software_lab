#pragma once

#include <vector>

#include "csr_graph.hpp"

constexpr long long SSSP_INF = (1LL << 60);

// Dijkstra's algorithm (all weights must be positive).
// Returns the distance to every vertex, SSSP_INF if unreachable.
std::vector<long long> dijkstra(const CSRGraph& g, int source);
