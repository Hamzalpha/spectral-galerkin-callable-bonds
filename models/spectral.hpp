#include "hull_white.hpp"
#include "cirplusplus.hpp"
#include "../math/tools.hpp"

class spectral {
public:

    const hull_white& hw;
    const cirplusplus& credit;

    int M;
    double rho;

    spectral(const hull_white& hw_,
             const cirplusplus& credit_,
             int M_, double rho_)
        : hw(hw_), credit(credit_),
          M(M_), rho(rho_) {}

    double rate_eigenvalue(int m) const {

        double a = hw.x.kappa;
        double sigma = hw.x.sigma;

        return -sigma*sigma/(2*a*a) + m*a;
    }

    double credit_eigenvalue(int n) const {

        const auto& y = credit.h;

        return y.kappa * y.theta * y.q_star()
               + n * y.gamma();
    }

    double eigenvalue(int m, int n) const {

        return rate_eigenvalue(m)
             + credit_eigenvalue(n);
    }

    double eigenfunction(int m, int n,
                     double x, double y) const {

    return rate_eigenfunction(m, x)
         * credit_eigenfunction(n, y);
}
double rate_eigenfunction(int m, double x) const {

    double a = hw.x.kappa;
    double sigma = hw.x.sigma;

    double sr = sigma / std::sqrt(2*a);
    double b_bar = -sigma*sigma/(a*a);

    double u = (x-b_bar)/sr;

    double w = std::exp(-x/a - sr*sr/(a*a));

    return w * hermite(m, u);
}

double credit_eigenfunction(int n, double y) const {

    const auto& h = credit.h;

    double d = h.d();
    double z = h.beta1()*y;

    double w = std::pow(h.beta1()/h.beta0(), d/2.0)
             * std::exp(-h.q_star()*y);

    return w * laguerre(n, d-1, z);
}
};