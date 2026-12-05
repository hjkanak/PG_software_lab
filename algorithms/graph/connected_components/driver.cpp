#include <iostream>

#include "connected_components.hpp"
#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Undirected, false, true);
    CSRGraph g = adjlist_to_csr(gf.adj, false);

    ComponentsResult res;
    double ms = time_ms([&] { res = connected_components(g); }, opt.runs);

    std::cout << "Algorithm: Connected Components\nNumber of components: " << res.count
              << "\nVertex Component\n";
    for (int v = 0; v < g.V; ++v) std::cout << v << ' ' << res.id[v] << '\n';
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
