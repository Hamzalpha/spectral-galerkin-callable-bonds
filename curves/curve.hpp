
#pragma once
#include <map>
#include "../math/tools.hpp"
class curve{
    protected:
    static inline double step  = 0.0001;
    public:
      std::map<double,double> nodes;
      curve(std::map<double,double> nodes_):nodes(nodes_){};
      void add_point(double t, double df);
      double discount(double t) const;
      double forward(double t) const;
      static void set_step(double s) { step = s; }
};