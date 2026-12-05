#pragma once

#include <vector>

#include "csr_graph.hpp"

struct PageRankResult {
    std::vector<double> rank;
    int iterations = 0;
    bool converged = false;
};

// Power iteration on a directed graph. Dangling vertices (out-degree 0)
// spread their rank evenly over all vertices.
PageRankResult pagerank(const CSRGraph& g, double damping, double tolerance, int max_iterations);
