#include "mst.hpp"

#include <algorithm>
#include <functional>
#include <numeric>
#include <queue>
#include <tuple>

namespace {

// Disjoint Set Union with path compression and union by size.
class DSU {
public:
    explicit DSU(int n) : parent_(n), size_(n, 1) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];
            x = parent_[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        return true;
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
};

}  // namespace

MSTResult kruskal_mst(const CSRGraph& g) {
    MSTResult res;

    // Build a sortable edge list from the CSR (each undirected edge once, u < v).
    std::vector<MSTEdge> edges;
    edges.reserve(g.col_idx.size() / 2);
    for (int u = 0; u < g.V; ++u)
        for (int i = g.row_ptr[u]; i < g.row_ptr[u + 1]; ++i)
            if (u < g.col_idx[i]) edges.push_back({u, g.col_idx[i], g.values[i]});

    std::sort(edges.begin(), edges.end(), [](const MSTEdge& a, const MSTEdge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    DSU dsu(g.V);
    for (const MSTEdge& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            res.edges.push_back(e);
            res.total_weight += e.w;
            if (static_cast<int>(res.edges.size()) == g.V - 1) break;
        }
    }
    res.connected = static_cast<int>(res.edges.size()) == g.V - 1;
    return res;
}

MSTResult prim_mst(const CSRGraph& g, int start) {
    MSTResult res;
    std::vector<char> in_tree(g.V, 0);

    // Queue items: (weight, vertex to add, parent already in the tree).
    using Item = std::tuple<long long, int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;

    int added = 0;
    pq.push(Item(0, start, -1));
    while (!pq.empty() && added < g.V) {
        long long w;
        int v, parent;
        std::tie(w, v, parent) = pq.top();
        pq.pop();
        if (in_tree[v]) continue;  // an older, more expensive entry

        in_tree[v] = 1;
        ++added;
        if (parent >= 0) {
            res.edges.push_back({parent, v, w});
            res.total_weight += w;
        }
        for (int i = g.row_ptr[v]; i < g.row_ptr[v + 1]; ++i)
            if (!in_tree[g.col_idx[i]]) pq.push(Item(g.values[i], g.col_idx[i], v));
    }
    res.connected = (added == g.V);
    return res;
}
