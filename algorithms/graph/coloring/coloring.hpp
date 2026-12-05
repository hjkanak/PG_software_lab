#pragma once

#include <vector>

#include "csr_graph.hpp"

struct ColoringResult {
    std::vector<int> color;  // color of every vertex, starting at 0
    int colors_used = 0;
};

// Greedy coloring with Welsh-Powell ordering (vertices by non-increasing degree).
ColoringResult greedy_coloring(const CSRGraph& g);

// Checks that no two adjacent vertices share a color.
bool is_valid_coloring(const CSRGraph& g, const std::vector<int>& color);
