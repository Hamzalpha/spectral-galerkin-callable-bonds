#include "../curves/curve.hpp"
#pragma once

class instrument{
    protected:
    double expiry;
    double underlying;
    instrument(double expiry_, double underlying_):expiry(expiry_),underlying(underlying_){};
    public:
    virtual double pv(const curve& c) const = 0;
    double get_expiry() const{
           return expiry;
    }
    virtual ~instrument() = default;
};