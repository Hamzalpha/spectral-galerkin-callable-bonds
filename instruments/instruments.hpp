#include "curve.hpp"

class instrument{
    protected:
    double expiry;
    double underlying;
    instrument(double expiry_, double underlying_):expiry(expiry_),underlying(underlying_){};
    public:
    virtual double discount_factor(const curve& c) const = 0;
    virtual ~instrument() = default;
};