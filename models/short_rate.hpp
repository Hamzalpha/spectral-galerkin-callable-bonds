#pragma once
#include <vector> 
class short_rate{
    protected:
    double r;
    short_rate(double r_):r(r_){};
    public:
    static inline int N = 50;
    static inline int M = 10;
    virtual  double Bond_affine_price(double t, double T, double r_) const = 0;
    virtual std::vector<double> rate(double t) const =0;
    virtual ~short_rate() = default;
};