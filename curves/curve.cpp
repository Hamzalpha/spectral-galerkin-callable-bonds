#include "curve.hpp"
#include <cmath>

void curve::add_point(double t, double df){
       nodes[t] = df;
};

double curve::discount(double t) const {
    auto exact = nodes.find(t);
    if (exact != nodes.end()){
        return exact->second;
    }

    auto first = nodes.begin();
    auto last = std::prev(nodes.end());
    if (t < first->first) {
        return first->second;
    }
    if (t >= last->first) {
        return last->second;
    }
    auto hi = nodes.lower_bound(t);
    auto lo = std::prev(hi);
    double w = (t - lo->first) / (hi->first - lo->first);
    return std::exp((1 - w) * std::log(lo->second) + w * std::log(hi->second));
};


double curve::forward(double t) const{

     auto f =[&](double t){
          return -std::log(discount(t));
     };
     double der = derivative(f,t+step,step);
     return der;
}