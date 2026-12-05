#include <iostream>

#include "bfs.hpp"
#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Either, false, false);

    const std::vector<std::string>& s = require_keyword(gf.extra, "SOURCE");
    if (s.size() != 1) throw InputError("SOURCE needs exactly one vertex");
    long long source = parse_int(s[0], "SOURCE");
    if (source < 0 || source >= gf.V) throw InputError("SOURCE is out of range");

    CSRGraph g = adjlist_to_csr(gf.adj, false);

    BFSResult res;
    double ms = time_ms([&] { res = bfs(g, static_cast<int>(source)); }, opt.runs);

    std::cout << "Algorithm: BFS\nSource: " << source << "\nTraversal:";
    for (int v : res.order) std::cout << ' ' << v;
    std::cout << "\nDistances:\n";
    for (int v = 0; v < g.V; ++v) {
        std::cout << v << ' ';
        if (res.dist[v] < 0) std::cout << "INF";
        else std::cout << res.dist[v];
        std::cout << '\n';
    }
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
