#include "deposit.hpp"

double deposit::pv(const curve& c) const{
       double output = 1-c.discount(expiry)*(1+expiry*underlying);
       return output;
}