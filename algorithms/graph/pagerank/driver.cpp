#include <iomanip>
#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "pagerank.hpp"
#include "timer.hpp"

static double single_value(const Keywords& kw, const char* key) {
    std::vector<std::string> v = require_keyword(kw, key);
    if (v.size() != 1) throw InputError(std::string(key) + " needs exactly one value");
    return parse_double(v[0], key);
}

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::DirectedLenient, false, false);

    if (gf.E != gf.listed_edges)
        std::cout << "Note: header says E = " << gf.E << " but " << gf.listed_edges
                  << " edges are listed; using the listed edges\n";

    double damping = single_value(gf.extra, "DAMPING");
    double tolerance = single_value(gf.extra, "TOLERANCE");
    double max_iter_d = single_value(gf.extra, "MAX_ITERATIONS");
    if (damping <= 0.0 || damping >= 1.0) throw InputError("DAMPING must satisfy 0 < d < 1");
    if (tolerance <= 0.0) throw InputError("TOLERANCE must be positive");
    if (max_iter_d < 1.0) throw InputError("MAX_ITERATIONS must be positive");
    int max_iter = static_cast<int>(max_iter_d);

    CSRGraph g = adjlist_to_csr(gf.adj, false);

    PageRankResult res;
    double ms = time_ms([&] { res = pagerank(g, damping, tolerance, max_iter); }, opt.runs);

    double sum = 0.0;
    for (double r : res.rank) sum += r;

    int dangling = 0;
    for (int u = 0; u < g.V; ++u)
        if (g.degree(u) == 0) ++dangling;

    std::cout << "Algorithm: PageRank\nDamping: " << damping << "\nVertex ranks:\n";
    std::cout << std::fixed << std::setprecision(6);
    for (int v = 0; v < g.V; ++v) std::cout << v << ' ' << res.rank[v] << '\n';
    std::cout << "Sum of ranks: " << sum << "\n";
    std::cout << "Iterations: " << res.iterations << "\n";
    std::cout << "Converged: " << (res.converged ? "true" : "false") << "\n";
    std::cout << "Dangling vertices: " << dangling << "\n";
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
