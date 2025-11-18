#ifndef PAYOFF_HPP
#define PAYOFF_HPP

#include <vector>

struct Payoff
{
    virtual double operator()(double ST) const = 0;

    virtual double operator()(const std::vector<double>& path) const
    {
        return operator()(path.back()); 
    }

    virtual ~Payoff() = default;                  
};

#endif

