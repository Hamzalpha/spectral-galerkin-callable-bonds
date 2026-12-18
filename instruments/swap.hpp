#include "instruments.hpp"
#pragma once

class swap: public instrument{
        protected:
        double frequency;
        std::vector<double> schedule;
        public:
        swap(double expiry_, double market_rate_, double frequency_):instrument(expiry_,  market_rate_),frequency(frequency_){
            int n = std::lround(expiry*frequency);
            double dt = 1/frequency;
            for (int i= 1;i<n+1;++i){
                  schedule.push_back(dt*i);
            }
        };
        double pv(const curve& c) const override;
};