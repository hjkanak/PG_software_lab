#include <iostream>

#include "dfs.hpp"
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

    std::vector<int> order;
    double ms = time_ms([&] { order = dfs(g, static_cast<int>(source)); }, opt.runs);

    std::cout << "Algorithm: DFS\nSource: " << source << "\nTraversal:";
    for (int v : order) std::cout << ' ' << v;
    std::cout << '\n';
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
