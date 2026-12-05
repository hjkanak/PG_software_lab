#pragma once

#include <string>
#include <vector>

constexpr long long FW_INF = (1LL << 60);

// Reads a V x V adjacency matrix file ("INF" marks a missing edge).
// Returns the matrix row-major; n receives V.
std::vector<long long> read_fw_matrix(const std::string& path, int& n);

// Floyd-Warshall on a row-major n x n matrix, updated in place.
// Returns true if a negative cycle exists (some diagonal entry < 0).
bool floyd_warshall(std::vector<long long>& dist, int n);
