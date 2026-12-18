#include "deposit.hpp"


double deposit::discount_factor(const curve& c) const{
       double df = 1/(1+expiry*underlying);
       return df;
}