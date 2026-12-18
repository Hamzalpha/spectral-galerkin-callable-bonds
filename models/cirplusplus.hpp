
#pragma once
#include<vector>
#include "short_rate.hpp"
#include "../curves/curve.hpp"
#include "cir.hpp"


class cirplusplus: public short_rate {
public:
cir h;
curve credit_curve;
cirplusplus(double k, double th, double s, curve cr_): short_rate(cr_.forward(0)), h(k, th, s, 0),credit_curve(cr_){};
double Bond_affine_price(double t, double T, double r_) const override;
std::vector<double> rate(double t) const override;
double phi(double t) const;
};
