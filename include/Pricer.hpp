#ifndef PRICER_HPP
#define PRICER_HPP

#include <vector>
#include "Option.hpp"
#include "Utils.hpp"

template<typename T>
class Pricer
{
    double MC_price_;
    double compute_MonteCarlo(const T& opt, MarketData mkt, int n_sim)
    {
        double maturity = opt.get_Maturity();
        double S0 = mkt.get_Spot();
        double sigma = mkt.get_volatility();
        double r = mkt.get_rates();

        double dt = maturity / 252;

        double sum = 0.0;

        for(int i=0; i<n_sim; i++)
        {
            std::vector<double> path;
            path.reserve(253);

            double S = S0;
            path.push_back(S);

            for(int j=0; j<252; j++)
            {
                S *= std::exp((r - 0.5*sigma*sigma)*dt + sigma*std::sqrt(dt)*rand_normal());
                path.push_back(S);
            }

            // LookbackOption doit fournir payoff_from_path()
            sum += opt.payoff_from_path(path);
        }

        return std::exp(-r*maturity) * (sum/n_sim);
    }

    public :
    Pricer(const T& opt, MarketData mkt)
    {
        MC_price_ = compute_MonteCarlo(opt, mkt,100000);
    }

    const double get_price() {return MC_price_;}
};

#endif