#ifndef SIMPLEMCPATH_H
#define SIMPLEMCPATH_H

#include "Random.h"
#include "PayOffLookback.h"
#include <cmath>
#include <vector>

/**
 * @brief Monte-Carlo path-based pricer for lookback options
 * 
 * Simulates paths of the underlying using geometric Brownian motion (log-Euler scheme)
 * and computes the expected discounted payoff of a lookback option.  
 * Supports antithetic variates for variance reduction.
 * 
 * @param payoff The payoff object derived from PayOffLookback
 * @param expiry Time to maturity of the option (in years)
 * @param spot Current spot price of the underlying
 * @param vol Volatility of the underlying (standard deviation)
 * @param r Risk-free interest rate
 * @param numPaths Number of Monte-Carlo simulation paths
 * @param numSteps Number of steps per path
 * @param seed Seed for the random number generator (default: 5489)
 * @param useAntithetic If true, use antithetic variates for variance reduction (default: false)
 * @return double Estimated option price
 * 
 * @note The payoff object must implement operator()(spotAtMaturity, minSpot, maxSpot)
 */
inline double SimpleMonteCarloPath(
    const PayOffLookback& payoff,
    double expiry,
    double spot,
    double vol,
    double r,
    unsigned long numPaths,
    unsigned long numSteps,
    unsigned long seed = 5489u,
    bool useAntithetic = false)
{
    const double dt = expiry / static_cast<double>(numSteps);       ///< Time step size
    const double drift = (r - 0.5 * vol * vol) * dt;               ///< Drift term
    const double volSqrtDt = vol * std::sqrt(dt);                  ///< Volatility term per step
    
    RNG rng(seed);                                                 ///< Random number generator
    double runningSum = 0.0;                                       ///< Accumulate payoffs
    
    for (unsigned long i = 0; i < numPaths; ++i) {
        if (useAntithetic) {
            // Store gaussians for antithetic pair
            std::vector<double> gaussVec(numSteps);
            
            // First path
            double thisSpot = spot, minSpot = spot, maxSpot = spot;
            for (unsigned long step = 0; step < numSteps; ++step) {
                double g = rng.Normal();
                gaussVec[step] = g;
                thisSpot *= std::exp(drift + volSqrtDt * g);
                if (thisSpot < minSpot) minSpot = thisSpot;
                if (thisSpot > maxSpot) maxSpot = thisSpot;
            }
            double payoff1 = payoff(thisSpot, minSpot, maxSpot);
            
            // Antithetic path (negative gaussians)
            double thisSpot2 = spot, minSpot2 = spot, maxSpot2 = spot;
            for (unsigned long step = 0; step < numSteps; ++step) {
                thisSpot2 *= std::exp(drift - volSqrtDt * gaussVec[step]);
                if (thisSpot2 < minSpot2) minSpot2 = thisSpot2;
                if (thisSpot2 > maxSpot2) maxSpot2 = thisSpot2;
            }
            double payoff2 = payoff(thisSpot2, minSpot2, maxSpot2);
            
            runningSum += 0.5 * (payoff1 + payoff2);
        }
        else {
            // Standard Monte-Carlo path
            double thisSpot = spot, minSpot = spot, maxSpot = spot;
            for (unsigned long step = 0; step < numSteps; ++step) {
                thisSpot *= std::exp(drift + volSqrtDt * rng.Normal());
                if (thisSpot < minSpot) minSpot = thisSpot;
                if (thisSpot > maxSpot) maxSpot = thisSpot;
            }
            runningSum += payoff(thisSpot, minSpot, maxSpot);
        }
    }
    
    // Discount the expected payoff to present value
    return std::exp(-r * expiry) * runningSum / static_cast<double>(numPaths);
}

#endif // SIMPLEMCPATH_H
