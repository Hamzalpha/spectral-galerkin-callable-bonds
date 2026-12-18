#include "cirplusplus.hpp"
#include <algorithm>

double cirplusplus::Bond_affine_price(double t, double T, double r_) const {
double market = credit_curve.discount(T) / credit_curve.discount(t);
double shift = h.Bond_affine_price(0, t, 0) / h.Bond_affine_price(0, T, 0);
return market * shift * h.Bond_affine_price(t, T, r_ - phi(t));
}

double cirplusplus::phi(double t) const {

    return credit_curve.forward(t)
           - h.kappa * h.theta * h.B(0, t);
}

std::vector<double> cirplusplus::rate(double t) const{
    double phi_ = phi(t);
    std::vector<double> v = h.rate(t);
    std::vector<double> output(v.size());
    std::transform(v.begin(), v.end(),output.begin(), [&](double x) { return x + phi_; });
    return output;
}