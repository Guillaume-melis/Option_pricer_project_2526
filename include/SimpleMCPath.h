#ifndef SIMPLEMCPATH_H
#define SIMPLEMCPATH_H

#include "Random.h"
#include "PayOffLookback.h"
#include <cmath>
#include <vector>

// Monte-Carlo path-based pricer for lookback options
// Uses geometric Brownian motion with log-Euler scheme
double SimpleMonteCarloPath(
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
    const double dt = expiry / static_cast<double>(numSteps);
    const double drift = (r - 0.5 * vol * vol) * dt;
    const double volSqrtDt = vol * std::sqrt(dt);
    
    RNG rng(seed);
    double runningSum = 0.0;
    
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
            double thisSpot = spot, minSpot = spot, maxSpot = spot;
            for (unsigned long step = 0; step < numSteps; ++step) {
                thisSpot *= std::exp(drift + volSqrtDt * rng.Normal());
                if (thisSpot < minSpot) minSpot = thisSpot;
                if (thisSpot > maxSpot) maxSpot = thisSpot;
            }
            runningSum += payoff(thisSpot, minSpot, maxSpot);
        }
    }
    
    return std::exp(-r * expiry) * runningSum / static_cast<double>(numPaths);
}

#endif // SIMPLEMCPATH_H
