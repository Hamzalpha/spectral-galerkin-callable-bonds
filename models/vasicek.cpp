
#include "vasicek.hpp"
#include<random>
#include<cmath>

double vasicek::Bond_affine_price(double t, double T, double r_) const {
    double tau = T-t;
    double B = (1 - exp(-kappa*tau)) / kappa;
    double A = exp((theta - (sigma*sigma)/(2*kappa*kappa)) * (B - tau) - (sigma*sigma*B*B)/(4*kappa));
    double P = A*exp(-B*r_);
    return P;

};

std::vector<double> vasicek::rate(double t) const {
    if (t==0){
        return std::vector<double>(N,r);
    }
    std::random_device rd;
    std::mt19937_64 engine(rd());
    std::normal_distribution<double> z(0,1);
    double dt = t/M;
    std::vector<double> rate_t(N,r);
    for(int i = 0; i<N;++i){
       for(int j=0;j<M;++j){
          rate_t[i]=rate_t[i]*exp(-kappa*dt)+theta*(1-exp(-kappa*dt)) + sqrt((pow(sigma,2)/(2*kappa))*(1-exp(-2*kappa*dt)))*z(engine);
       }
    }
    return rate_t;
};