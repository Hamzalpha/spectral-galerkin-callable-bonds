#pragma once
#include <functional>

inline double derivative(const std::function<double(double)>& f, double x, double h = 1e-4) {
    double deriv= (f(x+h)-f(x-h))/(2*h);
    return deriv;
}