#include "io_utils.hpp"

#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <sstream>

// ---------------------------------------------------------------- TokenReader

TokenReader::TokenReader(const std::string& path)
    : f_(std::fopen(path.c_str(), "rb")), buf_(1 << 20), pos_(0), len_(0) {
    if (!f_) throw InputError("Cannot open input file: " + path);
}

TokenReader::~TokenReader() {
    if (f_) std::fclose(f_);
}

bool TokenReader::refill() {
    len_ = std::fread(buf_.data(), 1, buf_.size(), f_);
    pos_ = 0;
    return len_ > 0;
}

bool TokenReader::try_next(std::string& tok) {
    tok.clear();
    for (;;) {
        if (pos_ >= len_ && !refill()) return !tok.empty();
        char c = buf_[pos_++];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            if (!tok.empty()) return true;
        } else {
            tok.push_back(c);
        }
    }
}

std::string TokenReader::next(const char* what) {
    std::string tok;
    if (!try_next(tok))
        throw InputError(std::string("Unexpected end of file while reading ") + what);
    return tok;
}

long long TokenReader::next_int(const char* what) { return parse_int(next(what), what); }

double TokenReader::next_double(const char* what) { return parse_double(next(what), what); }

// -------------------------------------------------------------------- parsing

std::vector<std::string> split_tokens(const std::string& line) {
    std::istringstream iss(line);
    std::vector<std::string> out;
    std::string t;
    while (iss >> t) out.push_back(t);
    return out;
}

long long parse_int(const std::string& tok, const char* what) {
    char* end = nullptr;
    errno = 0;
    long long v = std::strtoll(tok.c_str(), &end, 10);
    if (tok.empty() || *end != '\0' || errno == ERANGE)
        throw InputError(std::string("Invalid integer for ") + what + ": '" + tok + "'");
    return v;
}

double parse_double(const std::string& tok, const char* what) {
    char* end = nullptr;
    errno = 0;
    double v = std::strtod(tok.c_str(), &end);
    if (tok.empty() || *end != '\0')
        throw InputError(std::string("Invalid number for ") + what + ": '" + tok + "'");
    return v;
}

std::vector<std::string> require_keyword(const Keywords& kw, const std::string& key) {
    auto it = kw.find(key);
    if (it == kw.end()) throw InputError("Missing line: " + key);
    return it->second;
}

// ------------------------------------------------------------ graph file read

static bool next_content_line(std::istream& in, std::string& line) {
    while (std::getline(in, line)) {
        if (line.find_first_not_of(" \t\r\n") != std::string::npos) return true;
    }
    return false;
}

GraphFile read_graph_file(const std::string& path, GraphMode mode, bool weighted,
                          bool forbid_self_loops) {
    std::ifstream in(path);
    if (!in) throw InputError("Cannot open input file: " + path);

    GraphFile gf;
    std::string line;

    if (!next_content_line(in, line)) throw InputError("Input file is empty: " + path);
    std::vector<std::string> head = split_tokens(line);
    if (head.size() != 2) throw InputError("First line must be: V E");
    long long V = parse_int(head[0], "V");
    gf.E = parse_int(head[1], "E");
    if (V <= 0) throw InputError("V must be positive");
    if (gf.E < 0) throw InputError("E must not be negative");
    gf.V = static_cast<int>(V);
    gf.adj.assign(gf.V, {});

    long long total_entries = 0;
    const int per_edge = weighted ? 2 : 1;

    for (int i = 0; i < gf.V; ++i) {
        if (!next_content_line(in, line))
            throw InputError("Unexpected end of file: expected a line for vertex " +
                             std::to_string(i));
        std::vector<std::string> tok = split_tokens(line);
        if (tok.size() < 2)
            throw InputError("Line for vertex " + std::to_string(i) + " must start with: u degree");

        long long u = parse_int(tok[0], "vertex id");
        long long deg = parse_int(tok[1], "degree");
        if (u != i)
            throw InputError("Expected the line of vertex " + std::to_string(i) + " but found " +
                             std::to_string(u));
        if (deg < 0) throw InputError("Negative degree at vertex " + std::to_string(i));
        if (static_cast<long long>(tok.size()) != 2 + deg * per_edge)
            throw InputError("Degree/neighbour count mismatch at vertex " + std::to_string(i));

        gf.adj[i].reserve(static_cast<std::size_t>(deg));
        for (long long k = 0; k < deg; ++k) {
            long long v = parse_int(tok[2 + k * per_edge], "neighbour id");
            long long w = 1;
            if (weighted) w = parse_int(tok[3 + k * per_edge], "edge weight");
            if (v < 0 || v >= gf.V)
                throw InputError("Vertex id out of range at vertex " + std::to_string(i) + ": " +
                                 std::to_string(v));
            if (forbid_self_loops && v == i)
                throw InputError("Self-loop found at vertex " + std::to_string(i));
            gf.adj[i].push_back({static_cast<int>(v), w});
        }
        total_entries += deg;
    }

    // Trailing keyword lines (SOURCE, DAMPING, ...).
    while (next_content_line(in, line)) {
        std::vector<std::string> tok = split_tokens(line);
        std::string key = tok[0];
        tok.erase(tok.begin());
        gf.extra[key] = tok;
    }

    gf.listed_edges = (mode == GraphMode::Undirected) ? total_entries / 2 : total_entries;

    // Edge-count check.
    if (mode == GraphMode::DirectedLenient) {
        // E is informational only.
    } else if (mode == GraphMode::Directed) {
        if (total_entries != gf.E)
            throw InputError("E does not match the number of listed directed edges");
    } else if (mode == GraphMode::Undirected) {
        if (total_entries != 2 * gf.E)
            throw InputError("E does not match the adjacency lists (expected each edge twice)");
    } else {
        if (total_entries != gf.E && total_entries != 2 * gf.E)
            throw InputError("E does not match the adjacency lists");
    }

    // Undirected: no repeated neighbours, and every edge present in both lists
    // with the same weight.
    if (mode == GraphMode::Undirected) {
        std::vector<std::vector<AdjEntry>> sorted = gf.adj;
        for (auto& lst : sorted)
            std::sort(lst.begin(), lst.end(),
                      [](const AdjEntry& a, const AdjEntry& b) { return a.to < b.to; });
        for (int u = 0; u < gf.V; ++u) {
            for (std::size_t k = 0; k < sorted[u].size(); ++k) {
                const AdjEntry& e = sorted[u][k];
                if (k > 0 && sorted[u][k - 1].to == e.to)
                    throw InputError("Repeated neighbour " + std::to_string(e.to) +
                                     " at vertex " + std::to_string(u));
                const auto& other = sorted[e.to];
                auto it = std::lower_bound(
                    other.begin(), other.end(), u,
                    [](const AdjEntry& a, int key) { return a.to < key; });
                if (it == other.end() || it->to != u || it->w != e.w)
                    throw InputError("Edge " + std::to_string(u) + "-" + std::to_string(e.to) +
                                     " is not listed symmetrically");
            }
        }
    }
    return gf;
}
