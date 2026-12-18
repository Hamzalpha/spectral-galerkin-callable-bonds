#include "bootstrapper.hpp"

curve bootstrapper::build() const{
    curve c = curve(std::map<double, double>{{0.0,1.0}});
    for(const auto & instr:instruments){
        double x= 1;
        double expiry = instr->get_expiry();
        //newton raphson algo
        for (int iter= 0;iter<maxiter;++iter){
            c.add_point(expiry,x); // we update each time the curve 
                 double f = instr->pv(c);
                 if(std::abs(f)<tol){
                    break;
                 }
                c.add_point(expiry,x+step);
                double slope =(instr->pv(c)-f)/(step) ;
                if(std::abs(slope)<tol){
                    break; // something here should be updated TBU 
                }
                x = x - f/slope;
           }
        c.add_point(expiry,x);
    }
    return c;
}
