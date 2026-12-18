#include "instruments.hpp"
#pragma once

class deposit: public instrument{
        public:
        deposit(double expiry_, double market_rate_):instrument(expiry_,  market_rate_){};
        double discount_factor(const curve& c) const override;
};