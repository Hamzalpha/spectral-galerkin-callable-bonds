#pragma once
#include "short_rate.hpp"

class vasicek: public short_rate{
      double theta;
      double kappa;
      double sigma;
      public:
      vasicek(double theta_, double kappa_, double vol_,double r_): short_rate(r_), theta(theta_), kappa(kappa_), sigma(vol_) {};
      double Bond_affine_price(double t, double T, double r_) const override;
      std::vector<double> rate(double t) const override;
};