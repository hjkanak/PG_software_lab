#pragma once

#include <vector>

// One entry of an adjacency list: the neighbour and the edge weight
// (or capacity). Unweighted graphs use weight 1.
struct AdjEntry {
    int to;
    long long w;
};

using AdjList = std::vector<std::vector<AdjEntry>>;

// Compressed Sparse Row graph.
//   row_ptr[u] .. row_ptr[u+1]-1 is the range of u's edges in col_idx/values.
//   col_idx[i] is the neighbour at position i.
//   values[i]  is the weight/capacity at position i (empty if unweighted).
struct CSRGraph {
    int V = 0;
    bool weighted = false;
    std::vector<int> row_ptr;
    std::vector<int> col_idx;
    std::vector<long long> values;

    int degree(int u) const { return row_ptr[u + 1] - row_ptr[u]; }
    long long num_entries() const { return static_cast<long long>(col_idx.size()); }
};

// Converts an adjacency list into CSR. Neighbour order is preserved.
CSRGraph adjlist_to_csr(const AdjList& adj, bool weighted);
