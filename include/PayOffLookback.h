#ifndef PAYOFF_LOOKBACK_H
#define PAYOFF_LOOKBACK_H

// Abstract base class for lookback payoffs
class PayOffLookback {
public:
    virtual double operator()(double spotAtMaturity, double minSpot, double maxSpot) const = 0;
    virtual ~PayOffLookback() = default;
};

// Floating-strike lookback call: Payoff = S(T) - min S(t)
class PayOffLookbackCall : public PayOffLookback {
public:
    double operator()(double spotAtMaturity, double minSpot, double /*maxSpot*/) const override {
        return spotAtMaturity - minSpot;
    }
};

// Floating-strike lookback put: Payoff = max S(t) - S(T)
class PayOffLookbackPut : public PayOffLookback {
public:
    double operator()(double spotAtMaturity, double /*minSpot*/, double maxSpot) const override {
        return maxSpot - spotAtMaturity;
    }
};

#endif // PAYOFF_LOOKBACK_H
