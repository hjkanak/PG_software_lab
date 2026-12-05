#pragma once

#include <vector>

struct GDParams {
    std::vector<double> coeff;  // c0, c1, ..., cd in ascending power order
    double x0 = 0.0;
    double learning_rate = 0.0;
    double tolerance = 0.0;
    long long max_iterations = 0;
};

struct GDResult {
    double x = 0.0;
    double fx = 0.0;
    long long iterations = 0;
    bool converged = false;
};

// f(x) = c0 + c1*x + ... + cd*x^d  (Horner's method)
double poly_value(const std::vector<double>& coeff, double x);

// f'(x) = c1 + 2*c2*x + ... + d*cd*x^(d-1)
double poly_derivative(const std::vector<double>& coeff, double x);

GDResult gradient_descent(const GDParams& p);
