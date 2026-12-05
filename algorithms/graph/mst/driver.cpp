#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "mst.hpp"
#include "timer.hpp"

static void print_result(const char* title, const MSTResult& r, double ms, int runs) {
    std::cout << "Algorithm: " << title << "\nMST edges:\n";
    for (const MSTEdge& e : r.edges) std::cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
    std::cout << "Total MST weight: " << r.total_weight << "\n";
    print_time(ms, runs);
}

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    std::string which = "both";
    if (!opt.args.empty()) which = opt.args[0];
    if (which != "kruskal" && which != "prim" && which != "both")
        throw InputError("Algorithm must be kruskal, prim or both");

    GraphFile gf = read_graph_file(path, GraphMode::Undirected, true, true);
    CSRGraph g = adjlist_to_csr(gf.adj, true);

    MSTResult kr, pr;
    double t_kruskal = 0.0, t_prim = 0.0;

    if (which != "prim") t_kruskal = time_ms([&] { kr = kruskal_mst(g); }, opt.runs);
    if (which != "kruskal") t_prim = time_ms([&] { pr = prim_mst(g, 0); }, opt.runs);

    if ((which != "prim" && !kr.connected) || (which != "kruskal" && !pr.connected))
        throw InputError("The graph is not connected, so it has no spanning tree");

    if (which != "prim") print_result("Kruskal's MST", kr, t_kruskal, opt.runs);
    if (which == "both") std::cout << "\n";
    if (which != "kruskal") print_result("Prim's MST", pr, t_prim, opt.runs);

    if (which == "both")
        std::cout << "\nTotal weights equal: " << (kr.total_weight == pr.total_weight ? "yes" : "no")
                  << "\n";
}

int main(int argc, char** argv) {
    return run_driver(argc, argv, " [kruskal|prim|both]", run_one);
}
