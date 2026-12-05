// Common wrapper: one menu for compiling and running every algorithm.
// Run it from the repository root:  ./build/wrapper
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct Algo {
    std::string name;   // executable name: build/<name>
    std::string dir;    // folder below algorithms/
    std::string title;
};

static const std::vector<Algo> ALGOS = {
    {"gemm", "matrix/gemm", "GEMM (simple + blocking)"},
    {"bfs", "graph/bfs", "BFS"},
    {"dfs", "graph/dfs", "DFS"},
    {"sssp", "graph/sssp", "SSSP (Dijkstra)"},
    {"bellman_ford", "graph/bellman_ford", "Bellman-Ford"},
    {"floyd_warshall", "graph/floyd_warshall", "Floyd-Warshall"},
    {"triangle_counting", "graph/triangle_counting", "Triangle Counting"},
    {"betweenness", "graph/betweenness", "Betweenness Centrality"},
    {"connected_components", "graph/connected_components", "Connected Components"},
    {"mst", "graph/mst", "MST (Kruskal + Prim)"},
    {"maxflow", "graph/maxflow", "Max-flow / Min-cut (Dinic)"},
    {"coloring", "graph/coloring", "Vertex Coloring"},
    {"pagerank", "graph/pagerank", "PageRank"},
    {"gradient_descent", "optimization/gradient_descent", "Gradient Descent"},
    {"kmeans", "ml/kmeans", "K-Means Clustering"},
    {"fastmap", "ml/fastmap", "FastMap"},
};

static std::string exe_path(const Algo& a) { return "build/" + a.name; }
static std::string tests_dir(const Algo& a) { return "algorithms/" + a.dir + "/tests"; }

// Runs a shell command and reports a non-zero exit status.
static void run_command(const std::string& cmd) {
    int rc = std::system(cmd.c_str());
    if (rc != 0) std::cout << "(the program finished with a non-zero exit status)\n";
}

static bool read_line(const std::string& prompt, std::string& out) {
    std::cout << prompt << std::flush;
    return static_cast<bool>(std::getline(std::cin, out));
}

static void list_algorithms() {
    std::cout << "\nAvailable algorithms:\n";
    for (std::size_t i = 0; i < ALGOS.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << ALGOS[i].title
                  << (fs::exists(exe_path(ALGOS[i])) ? "" : "   [not compiled]") << "\n";
    }
}

// Returns the chosen algorithm index, or -1 on invalid input.
static int choose_algorithm() {
    list_algorithms();
    std::string s;
    if (!read_line("Choose an algorithm number: ", s)) return -1;
    int n = std::atoi(s.c_str());
    if (n < 1 || n > static_cast<int>(ALGOS.size())) {
        std::cout << "Error: invalid algorithm number.\n";
        return -1;
    }
    return n - 1;
}

static bool compile(const Algo& a) {
    std::cout << "\nCompiling " << a.title << " ...\n";
    int rc = std::system(("make " + a.name).c_str());
    if (rc != 0) {
        std::cout << "Error: compilation of " << a.name << " failed.\n";
        return false;
    }
    return true;
}

static bool executable_ready(const Algo& a) {
    if (!fs::exists(exe_path(a))) {
        std::cout << "Error: executable " << exe_path(a) << " not found. Compile it first.\n";
        return false;
    }
    return true;
}

static std::vector<std::string> list_tests(const Algo& a) {
    std::vector<std::string> files;
    std::error_code ec;
    if (!fs::is_directory(tests_dir(a), ec)) return files;
    for (const auto& e : fs::directory_iterator(tests_dir(a)))
        if (e.is_regular_file() && e.path().extension() == ".txt") files.push_back(e.path().string());
    std::sort(files.begin(), files.end());
    return files;
}

static void run_one_test(const Algo& a) {
    if (!executable_ready(a)) return;
    std::vector<std::string> files = list_tests(a);
    if (files.empty()) {
        std::cout << "Error: no test files found in " << tests_dir(a) << "\n";
        return;
    }
    std::cout << "\nTest files for " << a.title << ":\n";
    for (std::size_t i = 0; i < files.size(); ++i)
        std::cout << "  " << (i + 1) << ". " << fs::path(files[i]).filename().string() << "\n";

    std::string s;
    if (!read_line("Choose a test number (or type a file path): ", s)) return;
    std::string file;
    int n = std::atoi(s.c_str());
    if (n >= 1 && n <= static_cast<int>(files.size())) file = files[n - 1];
    else file = s;
    if (!fs::exists(file)) {
        std::cout << "Error: test file not found: " << file << "\n";
        return;
    }
    std::string opts;
    read_line("Extra options (e.g. --runs 5, block size, kruskal|prim) or press Enter: ", opts);
    std::string cmd = exe_path(a) + " \"" + file + "\" " + opts;
    std::cout << "\n";
    run_command(cmd);
}

static void run_all_tests(const Algo& a) {
    if (!executable_ready(a)) return;
    if (!fs::is_directory(tests_dir(a))) {
        std::cout << "Error: test directory not found: " << tests_dir(a) << "\n";
        return;
    }
    std::string opts;
    read_line("Extra options (e.g. --runs 5) or press Enter: ", opts);
    std::string cmd = exe_path(a) + " --all \"" + tests_dir(a) + "\" " + opts;
    std::cout << "\n";
    run_command(cmd);
}

static void print_menu() {
    std::cout << "\n=========== PG Software Lab ===========\n"
              << " 1. List algorithms\n"
              << " 2. Compile one algorithm\n"
              << " 3. Run one test file of an algorithm\n"
              << " 4. Run all test files of an algorithm\n"
              << " 5. Compile all algorithms\n"
              << " 6. Run all test files of all algorithms\n"
              << " 0. Exit\n";
}

int main() {
    if (!fs::exists("Makefile") || !fs::is_directory("algorithms")) {
        std::cout << "Error: run the wrapper from the repository root (the folder with the Makefile).\n";
        return 1;
    }

    std::string choice;
    for (;;) {
        print_menu();
        if (!read_line("Your choice: ", choice)) break;
        int c = std::atoi(choice.c_str());
        if (choice == "0") break;

        if (c == 1) {
            list_algorithms();
        } else if (c == 2) {
            int i = choose_algorithm();
            if (i >= 0) compile(ALGOS[i]);
        } else if (c == 3) {
            int i = choose_algorithm();
            if (i >= 0) run_one_test(ALGOS[i]);
        } else if (c == 4) {
            int i = choose_algorithm();
            if (i >= 0) run_all_tests(ALGOS[i]);
        } else if (c == 5) {
            std::cout << "\nCompiling all algorithms ...\n";
            if (std::system("make algorithms") != 0) std::cout << "Error: some algorithms failed to compile.\n";
        } else if (c == 6) {
            std::string opts;
            read_line("Extra options (e.g. --runs 5) or press Enter: ", opts);
            for (const Algo& a : ALGOS) {
                std::cout << "\n######## " << a.title << " ########\n";
                if (!fs::exists(exe_path(a))) {
                    std::cout << "Error: executable " << exe_path(a) << " not found, skipped.\n";
                    continue;
                }
                if (!fs::is_directory(tests_dir(a))) {
                    std::cout << "Error: test directory not found: " << tests_dir(a) << ", skipped.\n";
                    continue;
                }
                run_command(exe_path(a) + " --all \"" + tests_dir(a) + "\" " + opts);
            }
        } else {
            std::cout << "Error: invalid choice.\n";
        }
    }
    return 0;
}
