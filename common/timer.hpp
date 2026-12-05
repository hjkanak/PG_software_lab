#pragma once

#include <chrono>

// Simple stopwatch built on a steady (monotonic) clock.
class Timer {
public:
    Timer() : start_(std::chrono::steady_clock::now()) {}

    void restart() { start_ = std::chrono::steady_clock::now(); }

    // Milliseconds elapsed since construction or the last restart().
    double elapsed_ms() const {
        std::chrono::duration<double, std::milli> d =
            std::chrono::steady_clock::now() - start_;
        return d.count();
    }

private:
    std::chrono::steady_clock::time_point start_;
};

// Runs fn() `runs` times and returns the average time of one run in ms.
// Only the calls to fn() are inside the timed region.
template <class F>
double time_ms(F&& fn, int runs = 1) {
    if (runs < 1) runs = 1;
    Timer t;
    for (int i = 0; i < runs; ++i) fn();
    return t.elapsed_ms() / runs;
}
