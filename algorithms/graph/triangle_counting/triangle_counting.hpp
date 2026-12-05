#pragma once

#include <array>
#include <vector>

#include "csr_graph.hpp"

struct TriangleResult {
    long long count = 0;
    std::vector<std::array<int, 3>> triangles;  // filled only when requested
};

// Counts triangles in an undirected graph. Each triangle (a < b < c) is found once.
// If collect is true the triangles themselves are stored as well.
TriangleResult count_triangles(const CSRGraph& g, bool collect);
