// Random graph generator.
//   gen_graph <V> <E> <out_file> [options]
// Options:
//   --directed          directed graph (default: undirected)
//   --weights LO HI     random integer weights in [LO, HI] (default: unweighted)
//   --negative P        directed weighted graphs: shift weights with random vertex
//                       potentials in [0, P]; creates negative edges, no negative cycle
//   --connected         include a random spanning tree (undirected) or a tree
//                       rooted at vertex 0 (directed)
//   --tail "LINE"       append a line such as "SOURCE 0" (repeatable)
//   --format list|matrix  adjacency list (default) or V x V matrix with INF
//   --seed N            random seed (default 1)
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

struct Edge {
    int u, v;
    long long w;
};

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: gen_graph <V> <E> <out_file> [--directed] [--weights LO HI] "
                     "[--negative P] [--connected] [--tail LINE] [--format list|matrix] [--seed N]\n";
        return 1;
    }
    long long V = std::atoll(argv[1]);
    long long E = std::atoll(argv[2]);
    std::string out_path = argv[3];

    bool directed = false, weighted = false, connected = false, matrix = false;
    long long lo = 1, hi = 1, potential = 0;
    unsigned seed = 1;
    std::vector<std::string> tails;

    for (int i = 4; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--directed") directed = true;
        else if (a == "--connected") connected = true;
        else if (a == "--weights" && i + 2 < argc) {
            weighted = true;
            lo = std::atoll(argv[++i]);
            hi = std::atoll(argv[++i]);
        } else if (a == "--negative" && i + 1 < argc) potential = std::atoll(argv[++i]);
        else if (a == "--tail" && i + 1 < argc) tails.push_back(argv[++i]);
        else if (a == "--format" && i + 1 < argc) matrix = (std::string(argv[++i]) == "matrix");
        else if (a == "--seed" && i + 1 < argc) seed = static_cast<unsigned>(std::atoll(argv[++i]));
        else {
            std::cerr << "Unknown or incomplete option: " << a << "\n";
            return 1;
        }
    }
    if (V <= 0 || E < 0 || hi < lo) {
        std::cerr << "Invalid V, E or weight range\n";
        return 1;
    }
    long long max_edges = directed ? V * (V - 1) : V * (V - 1) / 2;
    long long tree_edges = connected ? V - 1 : 0;
    if (E > max_edges || E < tree_edges) {
        std::cerr << "E must be between " << tree_edges << " and " << max_edges << "\n";
        return 1;
    }

    std::mt19937_64 rng(seed);
    auto rand_range = [&](long long a, long long b) {
        return a + static_cast<long long>(rng() % static_cast<unsigned long long>(b - a + 1));
    };

    std::vector<long long> pot(V, 0);
    if (potential > 0)
        for (auto& p : pot) p = rand_range(0, potential);

    std::vector<Edge> edges;
    std::unordered_set<unsigned long long> used;
    auto key = [&](long long u, long long v) {
        if (!directed && u > v) std::swap(u, v);
        return static_cast<unsigned long long>(u) * static_cast<unsigned long long>(V) +
               static_cast<unsigned long long>(v);
    };
    auto add_edge = [&](int u, int v) {
        long long w = weighted ? rand_range(lo, hi) : 1;
        if (directed && potential > 0) w += pot[u] - pot[v];
        edges.push_back({u, v, w});
        used.insert(key(u, v));
    };

    if (connected)
        for (int i = 1; i < V; ++i) add_edge(static_cast<int>(rng() % i), i);

    while (static_cast<long long>(edges.size()) < E) {
        int u = static_cast<int>(rng() % V), v = static_cast<int>(rng() % V);
        if (u == v || used.count(key(u, v))) continue;
        add_edge(u, v);
    }

    std::FILE* f = std::fopen(out_path.c_str(), "w");
    if (!f) {
        std::cerr << "Cannot write " << out_path << "\n";
        return 1;
    }

    if (matrix) {
        const long long INF_MARK = -1;
        std::vector<long long> m(static_cast<size_t>(V) * V, INF_MARK);
        for (long long i = 0; i < V; ++i) m[i * V + i] = 0;
        std::vector<char> set(static_cast<size_t>(V) * V, 0);
        for (const Edge& e : edges) {
            m[static_cast<size_t>(e.u) * V + e.v] = e.w;
            set[static_cast<size_t>(e.u) * V + e.v] = 1;
            if (!directed) {
                m[static_cast<size_t>(e.v) * V + e.u] = e.w;
                set[static_cast<size_t>(e.v) * V + e.u] = 1;
            }
        }
        std::fprintf(f, "%lld\n", V);
        for (long long i = 0; i < V; ++i) {
            for (long long j = 0; j < V; ++j) {
                if (j) std::fputc(' ', f);
                if (i == j) std::fputs("0", f);
                else if (set[static_cast<size_t>(i) * V + j]) std::fprintf(f, "%lld", m[i * V + j]);
                else std::fputs("INF", f);
            }
            std::fputc('\n', f);
        }
    } else {
        std::vector<std::vector<std::pair<int, long long>>> adj(V);
        for (const Edge& e : edges) {
            adj[e.u].push_back({e.v, e.w});
            if (!directed) adj[e.v].push_back({e.u, e.w});
        }
        std::fprintf(f, "%lld %lld\n", V, E);
        for (long long u = 0; u < V; ++u) {
            std::sort(adj[u].begin(), adj[u].end());
            std::fprintf(f, "%lld %zu", u, adj[u].size());
            for (const auto& p : adj[u]) {
                if (weighted) std::fprintf(f, " %d %lld", p.first, p.second);
                else std::fprintf(f, " %d", p.first);
            }
            std::fputc('\n', f);
        }
        for (const std::string& t : tails) std::fprintf(f, "%s\n", t.c_str());
    }
    std::fclose(f);
    return 0;
}
