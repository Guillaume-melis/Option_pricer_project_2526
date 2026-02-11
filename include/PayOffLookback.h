#ifndef PAYOFF_LOOKBACK_H
#define PAYOFF_LOOKBACK_H

/**
 * @brief Abstract base class for lookback option payoffs
 * 
 * This class defines the interface for lookback option payoff computations.
 * Derived classes must implement the operator() to calculate the payoff 
 * given the spot price at maturity and the minimum/maximum spot over the life of the option.
 */
class PayOffLookback {
public:
    /**
     * @brief Compute the payoff of the lookback option
     * 
     * @param spotAtMaturity Spot price of the underlying at maturity
     * @param minSpot Minimum spot price observed during the life of the option
     * @param maxSpot Maximum spot price observed during the life of the option
     * @return double Payoff amount
     */
    virtual double operator()(double spotAtMaturity, double minSpot, double maxSpot) const = 0;

    /// Virtual destructor
    virtual ~PayOffLookback() = default;
};

/**
 * @brief Floating-strike lookback call payoff
 * 
 * Payoff is calculated as:  
 * \f$ \text{Payoff} = S(T) - \min_{0 \le t \le T} S(t) \f$  
 * where S(T) is the spot at maturity and min S(t) is the minimum spot over the life of the option.
 */
class PayOffLookbackCall : public PayOffLookback {
public:
    /**
     * @brief Compute the floating-strike lookback call payoff
     * 
     * @param spotAtMaturity Spot price at maturity
     * @param minSpot Minimum spot over the life of the option
     * @param maxSpot Ignored for call payoff
     * @return double Call option payoff
     */
    double operator()(double spotAtMaturity, double minSpot, double /*maxSpot*/) const override {
        return spotAtMaturity - minSpot;
    }
};

/**
 * @brief Floating-strike lookback put payoff
 * 
 * Payoff is calculated as:  
 * \f$ \text{Payoff} = \max_{0 \le t \le T} S(t) - S(T) \f$  
 * where S(T) is the spot at maturity and max S(t) is the maximum spot over the life of the option.
 */
class PayOffLookbackPut : public PayOffLookback {
public:
    /**
     * @brief Compute the floating-strike lookback put payoff
     * 
     * @param spotAtMaturity Spot price at maturity
     * @param minSpot Ignored for put payoff
     * @param maxSpot Maximum spot over the life of the option
     * @return double Put option payoff
     */
    double operator()(double spotAtMaturity, double /*minSpot*/, double maxSpot) const override {
        return maxSpot - spotAtMaturity;
    }
};

#endif // PAYOFF_LOOKBACK_H
