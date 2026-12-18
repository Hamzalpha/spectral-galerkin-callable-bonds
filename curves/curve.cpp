#include "curve.hpp"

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
    double a = (hi->second - lo->second) / (hi->first - lo->first);
    double b = lo->second - a * lo->first;
    return a * t + b;
};