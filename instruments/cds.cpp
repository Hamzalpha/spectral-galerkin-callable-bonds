#include "cds.hpp"

double cds::pv(const curve& c) const{
       double annuity = 0;
       double prot01 = (1-recovery)*(1-c.discount(schedule[0]))*rate_curve.discount(schedule[0]);;
       for(std::size_t i=0;i<schedule.size();++i){
            annuity+= c.discount(schedule[i])*rate_curve.discount(schedule[i])/frequency;
       }
        for(std::size_t i=0;i<schedule.size()-1;++i){
            prot01+= (1-recovery)*(c.discount(schedule[i])-c.discount(schedule[i+1]))*rate_curve.discount(schedule[i+1]);
       }
       double output = prot01-underlying*annuity; //assuming zero risky coupon recovery 
       return output;
}