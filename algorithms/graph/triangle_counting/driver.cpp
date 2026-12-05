#include <iostream>

#include "driver_utils.hpp"
#include "io_utils.hpp"
#include "timer.hpp"
#include "triangle_counting.hpp"

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    GraphFile gf = read_graph_file(path, GraphMode::Undirected, false, true);
    CSRGraph g = adjlist_to_csr(gf.adj, false);

    // The list of triangles is printed for small graphs (V <= 100) only.
    const bool collect = g.V <= 100;

    TriangleResult res;
    double ms = time_ms([&] { res = count_triangles(g, collect); }, opt.runs);

    std::cout << "Algorithm: Triangle Counting\nTotal triangles: " << res.count << "\n";
    if (collect) {
        std::cout << "Triangles found:\n";
        for (const auto& t : res.triangles)
            std::cout << "(" << t[0] << ", " << t[1] << ", " << t[2] << ")\n";
    }
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
