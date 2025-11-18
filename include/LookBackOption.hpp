#ifndef LOOKBACK_OPTION_HPP
#define LOOKBACK_OPTION_HPP

#include "Option.hpp"
#include <vector>
#include <algorithm>
#include <stdexcept>

class LookBackOption : public Option
{
public:
    enum class LookBackType { FloatingStrike, FixedStrike };

private:
    LookBackType lb_type_;

public:

    LookBackOption(double K, double T, OptionType type,
                   std::shared_ptr<Payoff> payoff,
                   LookBackType lb_type = LookBackType::FloatingStrike)
        : Option(K, T, type, payoff), lb_type_(lb_type)
    {}

    virtual ~LookBackOption() = default;

    LookBackType get_LookBackType() const { return lb_type_; }

    /**
     * La seule méthode que doit fournir l'Option :
     * elle prend un PATH ENTIER (simulé par le pricer)
     * et retourne le payoff correspondant.
     */
    double payoff_from_path(const std::vector<double>& path) const
    {
        double ST = path.back();
        double Smin = *std::min_element(path.begin(), path.end());
        double Smax = *std::max_element(path.begin(), path.end());

        if (lb_type_ == LookBackType::FloatingStrike)
        {
            // Floating strike
            if (get_OptionType() == OptionType::Call)
                return std::max(ST - Smin, 0.0);
            else
                return std::max(Smax - ST, 0.0);
        }
        else
        {
            // Fixed strike
            double K = get_Strike();
            if (get_OptionType() == OptionType::Call)
                return std::max(Smax - K, 0.0);
            else
                return std::max(K - Smin, 0.0);
        }
    }

    /**
     * simulate_payoff n'est plus une simulation MC,
     * mais juste la méthode imposée par Option.
     *
     * Le pricer simulera le PATH et l’enverra ici.
     */
    virtual double simulate_payoff(double S0,
                                   double r,
                                   double sigma,
                                   int n_steps = 252) const override
    {
        throw std::logic_error(
            "LookBackOption requires path-based payoff; simulation must be done by MultiPricer."
        );
    }
};

#endif
