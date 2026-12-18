#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>
#include "../curves/bootstrapper.hpp"
#include "../instruments/deposit.hpp"
#include "../instruments/swap.hpp"
#include "../instruments/cds.hpp"

std::vector<std::unique_ptr<instrument>> make_quotes() {
    std::vector<std::unique_ptr<instrument>> quotes;
    quotes.push_back(std::make_unique<deposit>(1.0 / 12, 0.0290));
    quotes.push_back(std::make_unique<deposit>(0.25, 0.0295));
    quotes.push_back(std::make_unique<deposit>(0.5, 0.0300));
    quotes.push_back(std::make_unique<swap>(1.0, 0.0305, 1.0));
    quotes.push_back(std::make_unique<swap>(2.0, 0.0310, 1.0));
    quotes.push_back(std::make_unique<swap>(3.0, 0.0315, 1.0));
    quotes.push_back(std::make_unique<swap>(5.0, 0.0325, 1.0));
    quotes.push_back(std::make_unique<swap>(7.0, 0.0335, 1.0));
    quotes.push_back(std::make_unique<swap>(10.0, 0.0345, 1.0));
    return quotes;
}
std::vector<std::unique_ptr<instrument>> make_cds_quotes() {
    std::vector<std::unique_ptr<instrument>> quotes;
    quotes.push_back(std::make_unique<cds>(1.0, 0.0060, 4.0, 0.4));
    quotes.push_back(std::make_unique<cds>(3.0, 0.0080, 4.0, 0.4));
    quotes.push_back(std::make_unique<cds>(5.0, 0.0100, 4.0, 0.4));
    quotes.push_back(std::make_unique<cds>(7.0, 0.0110, 4.0, 0.4));
    quotes.push_back(std::make_unique<cds>(10.0, 0.0120, 4.0, 0.4));
    return quotes;
}
int main() {
    bootstrapper b(make_quotes());
    curve c = b.build();

    std::cout << std::setprecision(10);
    for (const auto& q : make_quotes()) {
        double t = q->get_expiry();
        std::cout << "T = " << t << "  df = " << c.discount(t) << "  pv = " << q->pv(c) << '\n';
    }
    cds::set_rate_curve(c);
    curve credit = bootstrapper(make_cds_quotes()).build();
    for (const auto& q : make_cds_quotes()) {
    double t = q->get_expiry();
    std::cout << "T = " << t << "  S = " << credit.discount(t) << "  pv = " << q->pv(credit) << '\n';
}


}