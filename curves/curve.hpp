
#pragma once
#include <map>
class curve{
    public:
      std::map<double,double> nodes;
      curve(std::map<double,double> nodes_):nodes(nodes_){};
      void add_point(double t, double df);
      double discount(double t) const;
};