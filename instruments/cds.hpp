#include "instruments.hpp"
#pragma once

class cds: public instrument{
        protected:
        double frequency;
        double recovery;
        static inline curve rate_curve = curve(std::map<double, double>{{0.0, 1.0}});
        std::vector<double> schedule;
        public:
        cds(double expiry_, double spread, double frequency_, double recovery_):instrument(expiry_,  spread),frequency(frequency_),recovery(recovery_){
            int n = std::lround(expiry*frequency);
            double dt = 1/frequency;
            for (int i= 1;i<n+1;++i){
                  schedule.push_back(dt*i);
            }
        };
        double pv(const curve& credit_curve ) const override;
        static void set_rate_curve(const curve& c) { rate_curve = c; }

};