#include <iostream>

#include "coloring.hpp"
#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Undirected, false, true);
    CSRGraph g = adjlist_to_csr(gf.adj, false);

    ColoringResult res;
    double ms = time_ms([&] { res = greedy_coloring(g); }, opt.runs);

    std::cout << "Algorithm: Greedy Vertex Coloring\nVertex colors:\n";
    for (int v = 0; v < g.V; ++v) std::cout << v << ' ' << res.color[v] << '\n';
    std::cout << "Colors used: " << res.colors_used << "\n";
    print_time(ms, opt.runs);

    // The validity check is outside the timed region.
    std::cout << "Valid: " << (is_valid_coloring(g, res.color) ? "Yes" : "No") << "\n";
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
