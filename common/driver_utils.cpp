#include "driver_utils.hpp"

#include <algorithm>
#include <filesystem>
#include <iomanip>
#include <iostream>

#include "io_utils.hpp"

namespace fs = std::filesystem;

DriverOptions parse_options(const std::vector<std::string>& opts) {
    DriverOptions o;
    for (std::size_t i = 0; i < opts.size(); ++i) {
        if (opts[i] == "--runs") {
            if (i + 1 >= opts.size()) throw InputError("--runs needs a number");
            long long r = parse_int(opts[i + 1], "--runs");
            if (r < 1) throw InputError("--runs must be at least 1");
            o.runs = static_cast<int>(r);
            ++i;
        } else {
            o.args.push_back(opts[i]);
        }
    }
    return o;
}

void print_time(double ms, int runs) {
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Execution time: " << ms << " ms";
    if (runs > 1) std::cout << " (average of " << runs << " runs)";
    std::cout << "\n";
}

int run_driver(int argc, char** argv, const std::string& usage_extra,
               const std::function<void(const std::string&, const std::vector<std::string>&)>& run_one) {
    auto usage = [&]() {
        std::cerr << "Usage:\n"
                  << "  " << argv[0] << " <test_file> [--runs N]" << usage_extra << "\n"
                  << "  " << argv[0] << " --all <tests_dir> [--runs N]" << usage_extra << "\n";
    };

    if (argc < 2) {
        usage();
        return 1;
    }

    std::string first = argv[1];
    std::vector<std::string> opts;

    if (first == "--all") {
        if (argc < 3) {
            usage();
            return 1;
        }
        std::string dir = argv[2];
        for (int i = 3; i < argc; ++i) opts.push_back(argv[i]);

        std::error_code ec;
        if (!fs::is_directory(dir, ec)) {
            std::cerr << "Error: test directory not found: " << dir << "\n";
            return 1;
        }
        std::vector<std::string> files;
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt")
                files.push_back(entry.path().string());
        }
        std::sort(files.begin(), files.end());
        if (files.empty()) {
            std::cerr << "Error: no .txt test files in " << dir << "\n";
            return 1;
        }

        int failures = 0;
        for (const std::string& f : files) {
            std::cout << "=== Test: " << f << " ===\n";
            try {
                run_one(f, opts);
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
                ++failures;
            }
            std::cout << "\n";
        }
        return failures == 0 ? 0 : 1;
    }

    for (int i = 2; i < argc; ++i) opts.push_back(argv[i]);
    try {
        run_one(first, opts);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
