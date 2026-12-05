#include "gradient_descent.hpp"

#include <cmath>

double poly_value(const std::vector<double>& c, double x) {
    double r = 0.0;
    for (std::size_t i = c.size(); i-- > 0;) r = r * x + c[i];
    return r;
}

double poly_derivative(const std::vector<double>& c, double x) {
    double r = 0.0;
    for (std::size_t i = c.size(); i-- > 1;) r = r * x + static_cast<double>(i) * c[i];
    return r;
}

GDResult gradient_descent(const GDParams& p) {
    GDResult res;
    double x = p.x0;
    long long iter = 0;

    for (;;) {
        double grad = poly_derivative(p.coeff, x);
        if (std::fabs(grad) <= p.tolerance) {
            res.converged = true;
            break;
        }
        if (iter >= p.max_iterations) break;
        x -= p.learning_rate * grad;
        ++iter;
        if (!std::isfinite(x)) break;  // diverged
    }

    res.x = x;
    res.fx = poly_value(p.coeff, x);
    res.iterations = iter;
    return res;
}
