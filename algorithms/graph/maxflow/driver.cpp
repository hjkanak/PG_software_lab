#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "maxflow.hpp"
#include "timer.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Directed, true, false);

    for (const auto& lst : gf.adj)
        for (const AdjEntry& e : lst)
            if (e.w < 0) throw InputError("Capacities must not be negative");

    std::vector<std::string> sv = require_keyword(gf.extra, "SOURCE");
    std::vector<std::string> tv = require_keyword(gf.extra, "SINK");
    if (sv.size() != 1 || tv.size() != 1) throw InputError("SOURCE and SINK need one vertex each");
    long long s = parse_int(sv[0], "SOURCE");
    long long t = parse_int(tv[0], "SINK");
    if (s < 0 || s >= gf.V) throw InputError("SOURCE is out of range");
    if (t < 0 || t >= gf.V) throw InputError("SINK is out of range");
    if (s == t) throw InputError("SOURCE and SINK must be different");

    CSRGraph g = adjlist_to_csr(gf.adj, true);

    MaxFlowResult res;
    double ms = time_ms([&] { res = max_flow_min_cut(g, static_cast<int>(s), static_cast<int>(t)); },
                        opt.runs);

    std::cout << "Algorithm: Maxflow-Mincut\nSource: " << s << "\nSink: " << t << "\n";
    std::cout << "Maximum flow: " << res.max_flow << "\n";
    std::cout << "Minimum cut capacity: " << res.cut_capacity << "\n";
    std::cout << "Source side:";
    for (int v = 0; v < g.V; ++v)
        if (res.source_side[v]) std::cout << ' ' << v;
    std::cout << "\nSink side:";
    for (int v = 0; v < g.V; ++v)
        if (!res.source_side[v]) std::cout << ' ' << v;
    std::cout << "\nCut edges:\n";
    for (const CutEdge& e : res.cut_edges) std::cout << e.u << ' ' << e.v << ' ' << e.capacity << '\n';
    print_time(ms, opt.runs);

    std::cout << "Max flow equals min cut: " << (res.max_flow == res.cut_capacity ? "yes" : "no") << "\n";
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
