
#pragma once
#include<cmath>
#include<vector>
#include<random>
#include "short_rate.hpp"


class cir: public short_rate {
public:
    double kappa;
    double theta;
    double sigma;

    cir(double k, double th, double s, double r0)
        : short_rate(r0),kappa(k), theta(th), sigma(s) {}

    double gamma() const {
        return std::sqrt(kappa*kappa + 2*sigma*sigma);
    }

    double d() const {
        return 2*kappa*theta / (sigma*sigma);
    }

    double beta0() const {
        return 2*kappa / (sigma*sigma);
    }

    double beta1() const {
        return 2*gamma() / (sigma*sigma);
    }

    double q_star() const {
        return 2.0 / (gamma() + kappa);
    }

    bool strict_feller() const {
        return 2*kappa*theta > sigma*sigma;
    }
    double B(double t, double T) const {

    double g = gamma();
    double u = -std::expm1(-g*(T-t));

    return 2*u / (2*g + (kappa-g)*u);
}

    double Bond_affine_price(double t, double T,
                    double lambda_t) const override {

        double tau = T - t;
        double g = gamma();

        double u = -std::expm1(-g*tau);
        double denominator = 2*g + (kappa-g)*u;

        double B = 2*u / denominator;

        double logA = d() * (
            0.5*(kappa-g)*tau
            - std::log1p((kappa-g)*u/(2*g))
        );

        return std::exp(logA - B*lambda_t);
    }
    std::vector<double> rate(double t) const override {

    if (t == 0) {
        return std::vector<double>(N, r);
    }

    std::random_device rd;
    std::mt19937_64 engine(rd());

    double shape = 2 * kappa * theta / (sigma * sigma);

    double scale = (sigma * sigma / (2 * kappa))
                 * (1 - std::exp(-kappa * t));

    // starting above zero adds a Poisson number to the gamma shape
    double mean = r * std::exp(-kappa * t) / scale;

    std::vector<double> rate_t(N, 0.0);

    for (int i = 0; i < N; ++i) {
        int k = 0;
        if (mean > 0) {
            k = std::poisson_distribution<int>(mean)(engine);
        }
        std::gamma_distribution<double> gamma(shape + k, scale);
        rate_t[i] = gamma(engine);
    }

    return rate_t;
}
};