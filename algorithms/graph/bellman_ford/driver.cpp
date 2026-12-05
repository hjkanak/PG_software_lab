#include <iostream>

#include "bellman_ford.hpp"
#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Directed, true, false);

    std::vector<std::string> s = require_keyword(gf.extra, "SOURCE");
    if (s.size() != 1) throw InputError("SOURCE needs exactly one vertex");
    long long source = parse_int(s[0], "SOURCE");
    if (source < 0 || source >= gf.V) throw InputError("SOURCE is out of range");

    CSRGraph g = adjlist_to_csr(gf.adj, true);

    BellmanFordResult res;
    double ms = time_ms([&] { res = bellman_ford(g, static_cast<int>(source)); }, opt.runs);

    std::cout << "Algorithm: Bellman-Ford\nSource: " << source << "\n";
    if (res.negative_cycle) {
        std::cout << "Negative cycle: true\n";
    } else {
        std::cout << "Vertex Distance\n";
        for (int v = 0; v < g.V; ++v) {
            std::cout << v << ' ';
            if (res.dist[v] >= BF_INF) std::cout << "INF";
            else std::cout << res.dist[v];
            std::cout << '\n';
        }
        std::cout << "Negative cycle: none\n";
    }
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
