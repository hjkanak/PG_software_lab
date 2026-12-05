#pragma once

#include <utility>
#include <vector>

struct FastMapResult {
    std::vector<double> coords;                 // n * k, row-major
    std::vector<std::pair<int, int>> pivots;    // one pivot pair per dimension
};

// dist is the full row-major n x n distance matrix (it is not modified).
// Pivot selection starts from a pseudo-random object (fixed seed, reproducible)
// and moves to the farthest object twice.
FastMapResult fastmap(const std::vector<double>& dist, int n, int k, unsigned seed = 42);

// Average |original distance - embedded distance| over all pairs i < j.
double fastmap_average_error(const std::vector<double>& dist, int n, int k,
                             const std::vector<double>& coords);
