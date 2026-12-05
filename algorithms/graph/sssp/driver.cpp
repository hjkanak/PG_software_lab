#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "sssp.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Either, true, false);

    for (const auto& lst : gf.adj)
        for (const AdjEntry& e : lst)
            if (e.w <= 0) throw InputError("SSSP requires every edge weight to be positive");

    const std::vector<std::string>& s = require_keyword(gf.extra, "SOURCE");
    if (s.size() != 1) throw InputError("SOURCE needs exactly one vertex");
    long long source = parse_int(s[0], "SOURCE");
    if (source < 0 || source >= gf.V) throw InputError("SOURCE is out of range");

    CSRGraph g = adjlist_to_csr(gf.adj, true);

    std::vector<long long> dist;
    double ms = time_ms([&] { dist = dijkstra(g, static_cast<int>(source)); }, opt.runs);

    std::cout << "Algorithm: SSSP\nSource: " << source << "\nVertex Distance\n";
    for (int v = 0; v < g.V; ++v) {
        std::cout << v << ' ';
        if (dist[v] >= SSSP_INF) std::cout << "INF";
        else std::cout << dist[v];
        std::cout << '\n';
    }
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
