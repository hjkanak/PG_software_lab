#pragma once

#include <vector>

#include "csr_graph.hpp"

struct MSTEdge {
    int u;
    int v;
    long long w;
};

struct MSTResult {
    std::vector<MSTEdge> edges;
    long long total_weight = 0;
    bool connected = true;  // false if the graph has no spanning tree
};

// Kruskal: sort all edges, add an edge when it joins two different components.
MSTResult kruskal_mst(const CSRGraph& g);

// Prim: grow one tree from 'start' using a min-priority queue.
MSTResult prim_mst(const CSRGraph& g, int start);
