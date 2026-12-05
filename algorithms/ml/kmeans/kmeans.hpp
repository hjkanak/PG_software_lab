#pragma once

#include <vector>

struct KMeansParams {
    int n = 0;                   // number of points
    int d = 0;                   // dimensions
    int k = 0;                   // clusters
    int max_iterations = 0;
    double tolerance = 0.0;
};

struct KMeansResult {
    std::vector<int> assignment;     // cluster of every point
    std::vector<double> centroids;   // k * d values, row-major
    double wcss = 0.0;               // within-cluster sum of squares
    int iterations = 0;
    bool converged = false;
};

// points is row-major (n * d). The first k points are the initial centroids.
KMeansResult kmeans(const std::vector<double>& points, const KMeansParams& p);
