#pragma once

#include <vector>

#include "csr_graph.hpp"

// Raw (unnormalised) betweenness centrality of every vertex of an unweighted,
// undirected graph, computed with Brandes' algorithm. Each unordered pair of
// vertices is counted once.
std::vector<double> betweenness_centrality(const CSRGraph& g);
