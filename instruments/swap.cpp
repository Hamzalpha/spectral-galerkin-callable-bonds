#include "swap.hpp"

double swap::pv(const curve& c) const{
       double annuity = 0;
       for(std::size_t i=0;i<schedule.size();++i){
            annuity+= c.discount(schedule[i])/frequency;
       }
       double output = 1 - c.discount(expiry) - underlying * annuity;
       return output;

}