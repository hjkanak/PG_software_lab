#pragma once

#include <vector>

#include "csr_graph.hpp"

struct ComponentsResult {
    int count = 0;
    std::vector<int> id;  // component id of every vertex, ids start at 0
};

// Component ids are assigned in the order components are first discovered
// when scanning vertices 0, 1, 2, ...
ComponentsResult connected_components(const CSRGraph& g);
