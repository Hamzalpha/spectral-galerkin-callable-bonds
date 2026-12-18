#pragma once
#include "vasicek.hpp"
#include "../curves/curve.hpp"

class hull_white: public short_rate{
    vasicek x;        // the OU with zero mean 
    curve market_curve;     
public:
    hull_white(double a, double sigma, const curve& market_):short_rate(market_.forward(0)),x(vasicek(0,a,sigma,0)),market_curve(market_){};
    double Bond_affine_price(double t, double T, double r_) const override;
    std::vector<double> rate(double t) const override;
    double phi(double t) const;
};