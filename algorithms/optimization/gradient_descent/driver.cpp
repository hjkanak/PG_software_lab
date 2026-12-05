#include <cctype>
#include <iomanip>
#include <iostream>

#include "driver_utils.hpp"
#include "gradient_descent.hpp"
#include "io_utils.hpp"
#include "timer.hpp"

static double single_value(const Keywords& kw, const char* key) {
    std::vector<std::string> v = require_keyword(kw, key);
    if (v.size() != 1) throw InputError(std::string(key) + " needs exactly one value");
    return parse_double(v[0], key);
}

static GDParams read_params(const std::string& path, int& degree) {
    // The file is a handful of "KEY value ..." lines.
    TokenReader in(path);
    Keywords kw;
    std::string tok, key;
    std::vector<std::string> vals;
    auto flush = [&]() {
        if (!key.empty()) kw[key] = vals;
        vals.clear();
    };
    while (in.try_next(tok)) {
        bool is_key = !tok.empty() && (std::isalpha(static_cast<unsigned char>(tok[0])) != 0);
        if (is_key) {
            flush();
            key = tok;
        } else {
            vals.push_back(tok);
        }
    }
    flush();

    double d = single_value(kw, "DEGREE");
    if (d < 1.0 || d != static_cast<long long>(d)) throw InputError("DEGREE must be an integer >= 1");
    degree = static_cast<int>(d);

    GDParams p;
    std::vector<std::string> coeffs = require_keyword(kw, "COEFFICIENTS");
    if (static_cast<int>(coeffs.size()) != degree + 1)
        throw InputError("COEFFICIENTS must contain exactly DEGREE + 1 values");
    for (const std::string& c : coeffs) p.coeff.push_back(parse_double(c, "coefficient"));

    p.x0 = single_value(kw, "INITIAL_X");
    p.learning_rate = single_value(kw, "LEARNING_RATE");
    p.tolerance = single_value(kw, "TOLERANCE");
    double n = single_value(kw, "MAX_ITERATIONS");
    if (p.learning_rate <= 0.0) throw InputError("LEARNING_RATE must be positive");
    if (p.tolerance <= 0.0) throw InputError("TOLERANCE must be positive");
    if (n < 1.0) throw InputError("MAX_ITERATIONS must be positive");
    p.max_iterations = static_cast<long long>(n);
    return p;
}

static void run_one(const std::string& path, const std::vector<std::string>& raw) {
    DriverOptions opt = parse_options(raw);
    int degree = 0;
    GDParams p = read_params(path, degree);

    GDResult res;
    double ms = time_ms([&] { res = gradient_descent(p); }, opt.runs);

    std::cout << "Algorithm: Gradient Descent\nDegree: " << degree << "\n";
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Final x: " << res.x << "\nFinal f(x): " << res.fx << "\n";
    std::cout << "Iterations: " << res.iterations << "\n";
    std::cout << "Converged: " << (res.converged ? "true" : "false") << "\n";
    print_time(ms, opt.runs);
}

int main(int argc, char** argv) { return run_driver(argc, argv, "", run_one); }
