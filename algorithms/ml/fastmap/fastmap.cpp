#include "fastmap.hpp"

#include <cmath>
#include <random>

namespace {

// Squared distance between objects a and b after removing the part already
// explained by the first 'dims_done' coordinates (this is the "deflation"
// step, computed on demand so the input matrix never has to be modified).
double residual_sq(const std::vector<double>& dist, int n, int k, const std::vector<double>& coords,
                   int dims_done, int a, int b) {
    double d = dist[static_cast<std::size_t>(a) * n + b];
    double r = d * d;
    for (int t = 0; t < dims_done; ++t) {
        double diff = coords[static_cast<std::size_t>(a) * k + t] -
                      coords[static_cast<std::size_t>(b) * k + t];
        r -= diff * diff;
    }
    return r > 0.0 ? r : 0.0;
}

int farthest_from(const std::vector<double>& dist, int n, int k, const std::vector<double>& coords,
                  int dims_done, int from) {
    int best = from;
    double best_d = -1.0;
    for (int j = 0; j < n; ++j) {
        double d = residual_sq(dist, n, k, coords, dims_done, from, j);
        if (d > best_d) {
            best_d = d;
            best = j;
        }
    }
    return best;
}

}  // namespace

FastMapResult fastmap(const std::vector<double>& dist, int n, int k, unsigned seed) {
    FastMapResult res;
    res.coords.assign(static_cast<std::size_t>(n) * k, 0.0);
    std::mt19937 rng(seed);

    for (int dim = 0; dim < k; ++dim) {
        // Pivot selection: random object -> farthest -> farthest (repeated once).
        int a = static_cast<int>(rng() % static_cast<unsigned>(n));
        int b = farthest_from(dist, n, k, res.coords, dim, a);
        a = farthest_from(dist, n, k, res.coords, dim, b);
        b = farthest_from(dist, n, k, res.coords, dim, a);
        if (a > b) std::swap(a, b);
        res.pivots.push_back({a, b});

        double dab2 = residual_sq(dist, n, k, res.coords, dim, a, b);
        if (dab2 <= 0.0) continue;  // nothing left to explain: coordinates stay 0
        double dab = std::sqrt(dab2);

        // Project every object onto the line through the pivots (law of cosines).
        for (int i = 0; i < n; ++i) {
            double dai2 = residual_sq(dist, n, k, res.coords, dim, a, i);
            double dbi2 = residual_sq(dist, n, k, res.coords, dim, b, i);
            res.coords[static_cast<std::size_t>(i) * k + dim] = (dai2 + dab2 - dbi2) / (2.0 * dab);
        }
    }
    return res;
}

double fastmap_average_error(const std::vector<double>& dist, int n, int k,
                             const std::vector<double>& coords) {
    double total = 0.0;
    long long pairs = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            double e2 = 0.0;
            for (int t = 0; t < k; ++t) {
                double diff = coords[static_cast<std::size_t>(i) * k + t] -
                              coords[static_cast<std::size_t>(j) * k + t];
                e2 += diff * diff;
            }
            total += std::fabs(dist[static_cast<std::size_t>(i) * n + j] - std::sqrt(e2));
            ++pairs;
        }
    }
    return pairs ? total / pairs : 0.0;
}
