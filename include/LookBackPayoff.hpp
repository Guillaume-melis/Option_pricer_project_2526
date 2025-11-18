#ifndef LOOK_BACK_PAYOFF_HPP
#define LOOK_BACK_PAYOFF_HPP

#include "Payoff.hpp"
#include <vector> 
#include "Option.hpp"

class LookBackPayoff : public Payoff
{
public:
    LookBackPayoff(OptionType type) : type_(type) {}

    virtual double operator()(double ST) const override
    {
        return 0.0;
    }

    virtual double operator()(const std::vector<double>& path) const override
    {
        double ST = path.back();
        double Smin = *std::min_element(path.begin(), path.end());
        double Smax = *std::max_element(path.begin(), path.end());

        if (type_ == OptionType::Call)
            return std::max(ST - Smin, 0.0);

        return std::max(Smax - ST, 0.0);
    }

private:
    OptionType type_;
};


#endif