#pragma once
#include <memory>
#include <utility>
#include <vector>
#include "../instruments/instruments.hpp"

class bootstrapper{
    static inline int maxiter= 20;
    static inline double tol= 1e-12;
    static inline double step = 0.0001;
    protected:
    const std::vector<std::unique_ptr<instrument>> instruments;
    public:
    bootstrapper(std::vector<std::unique_ptr<instrument>> instruments_):instruments(std::move(instruments_)){};
    curve build() const;
    static void set_maxiter(int nbr){ maxiter= nbr;}
    static void set_tol(int tol_){ tol= tol_;}
};
 