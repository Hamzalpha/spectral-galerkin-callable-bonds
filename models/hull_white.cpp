
#include "hull_white.hpp"
#include<random>
#include<cmath>
#include <algorithm>


double hull_white::Bond_affine_price(double t, double T, double r_) const {
double market = market_curve.discount(T) / market_curve.discount(t);
double shift = x.Bond_affine_price(0, t, 0) / x.Bond_affine_price(0, T, 0);
return market * shift * x.Bond_affine_price(t, T, r_ - phi(t));
}

double hull_white::phi(double t) const{
double g = 1 - std::exp(-x.kappa * t);
double output = market_curve.forward(t)+0.5*x.sigma*x.sigma*g*g/(x.kappa * x.kappa);
return output;

}

std::vector<double> hull_white::rate(double t) const{
    double phi_ = phi(t);
    std::vector<double> v = x.rate(t);
    std::vector<double> output(v.size());
    std::transform(v.begin(), v.end(),output.begin(), [&](double x) { return x + phi_; });
    return output;
}