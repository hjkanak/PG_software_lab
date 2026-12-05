#pragma once

#include <vector>

#include "csr_graph.hpp"

struct CutEdge {
    int u;
    int v;
    long long capacity;
};

struct MaxFlowResult {
    long long max_flow = 0;
    long long cut_capacity = 0;
    std::vector<char> source_side;  // 1 if the vertex is on the source side of the min cut
    std::vector<CutEdge> cut_edges;
};

// Dinic's algorithm on a directed capacity graph, followed by min-cut extraction
// from the final residual graph.
MaxFlowResult max_flow_min_cut(const CSRGraph& g, int source, int sink);
