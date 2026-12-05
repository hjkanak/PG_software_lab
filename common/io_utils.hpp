#pragma once

#include <cstdio>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "csr_graph.hpp"

// Thrown for any problem with an input file (missing, malformed, invalid).
class InputError : public std::runtime_error {
public:
    explicit InputError(const std::string& msg) : std::runtime_error(msg) {}
};

// Fast whitespace-separated token reader (used for large matrices/point sets).
class TokenReader {
public:
    explicit TokenReader(const std::string& path);
    ~TokenReader();
    TokenReader(const TokenReader&) = delete;
    TokenReader& operator=(const TokenReader&) = delete;

    bool try_next(std::string& tok);
    std::string next(const char* what);
    long long next_int(const char* what);
    double next_double(const char* what);

private:
    bool refill();
    std::FILE* f_;
    std::vector<char> buf_;
    std::size_t pos_;
    std::size_t len_;
};

std::vector<std::string> split_tokens(const std::string& line);
long long parse_int(const std::string& tok, const char* what);
double parse_double(const std::string& tok, const char* what);

// Keyword lines such as "SOURCE 0" or "COEFFICIENTS 1 2 3".
using Keywords = std::map<std::string, std::vector<std::string>>;

// How the edges in an adjacency-list file are interpreted.
enum class GraphMode {
    Directed,    // only outgoing edges are listed; E must match exactly
    DirectedLenient,  // only outgoing edges are listed; E is informational
    Undirected,  // every edge appears in both endpoint lists
    Either       // structure is checked only loosely (BFS / DFS)
};

struct GraphFile {
    int V = 0;
    long long E = 0;              // value written in the header
    long long listed_edges = 0;   // edge entries actually listed in the file
    AdjList adj;
    Keywords extra;  // trailing keyword lines
};

// Reads and validates an adjacency-list file.
//   weighted:          each neighbour is followed by a weight
//   forbid_self_loops: reject edges u -> u
GraphFile read_graph_file(const std::string& path, GraphMode mode, bool weighted,
                          bool forbid_self_loops);

// Returns a copy of the keyword's values, or throws InputError if it is missing.
std::vector<std::string> require_keyword(const Keywords& kw, const std::string& key);
