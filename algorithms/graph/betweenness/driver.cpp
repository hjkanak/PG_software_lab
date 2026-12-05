#include <iomanip>
#include <iostream>

#include "betweenness.hpp"
#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Undirected, false, true);
    CSRGraph g = adjlist_to_csr(gf.adj, false);

    std::vector<double> bc;
    double ms = time_ms([&] { bc = betweenness_centrality(g); }, opt.runs);

    std::cout << "Algorithm: Betweenness Centrality\nVertex Centrality\n";
    std::cout << std::fixed << std::setprecision(2);
    for (int v = 0; v < g.V; ++v) std::cout << v << ' ' << bc[v] << '\n';
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
