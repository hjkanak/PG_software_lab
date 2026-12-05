#include "kmeans.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

KMeansResult kmeans(const std::vector<double>& pts, const KMeansParams& p) {
    const int n = p.n, d = p.d, k = p.k;
    KMeansResult res;
    res.assignment.assign(n, -1);
    res.centroids.assign(pts.begin(), pts.begin() + static_cast<std::size_t>(k) * d);

    std::vector<double> sums(static_cast<std::size_t>(k) * d);
    std::vector<int> counts(k);

    for (int iter = 1; iter <= p.max_iterations; ++iter) {
        res.iterations = iter;

        // Assignment step: each point goes to its nearest centroid.
        bool changed = false;
        for (int i = 0; i < n; ++i) {
            const double* x = &pts[static_cast<std::size_t>(i) * d];
            int best = 0;
            double best_dist = std::numeric_limits<double>::max();
            for (int c = 0; c < k; ++c) {
                const double* cen = &res.centroids[static_cast<std::size_t>(c) * d];
                double dist = 0.0;
                for (int j = 0; j < d; ++j) {
                    double diff = x[j] - cen[j];
                    dist += diff * diff;
                }
                if (dist < best_dist) {
                    best_dist = dist;
                    best = c;
                }
            }
            if (res.assignment[i] != best) {
                res.assignment[i] = best;
                changed = true;
            }
        }

        // Update step: each centroid becomes the mean of its points.
        std::fill(sums.begin(), sums.end(), 0.0);
        std::fill(counts.begin(), counts.end(), 0);
        for (int i = 0; i < n; ++i) {
            int c = res.assignment[i];
            ++counts[c];
            for (int j = 0; j < d; ++j)
                sums[static_cast<std::size_t>(c) * d + j] += pts[static_cast<std::size_t>(i) * d + j];
        }

        double max_shift = 0.0;
        for (int c = 0; c < k; ++c) {
            if (counts[c] == 0) continue;  // empty cluster keeps its old centroid
            double shift = 0.0;
            for (int j = 0; j < d; ++j) {
                double nv = sums[static_cast<std::size_t>(c) * d + j] / counts[c];
                double diff = nv - res.centroids[static_cast<std::size_t>(c) * d + j];
                shift += diff * diff;
                res.centroids[static_cast<std::size_t>(c) * d + j] = nv;
            }
            max_shift = std::max(max_shift, std::sqrt(shift));
        }

        if (!changed || max_shift <= p.tolerance) {
            res.converged = true;
            break;
        }
    }

    // Final within-cluster sum of squares.
    res.wcss = 0.0;
    for (int i = 0; i < n; ++i) {
        const double* x = &pts[static_cast<std::size_t>(i) * d];
        const double* cen = &res.centroids[static_cast<std::size_t>(res.assignment[i]) * d];
        for (int j = 0; j < d; ++j) {
            double diff = x[j] - cen[j];
            res.wcss += diff * diff;
        }
    }
    return res;
}
