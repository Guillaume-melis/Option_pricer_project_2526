#ifndef SIMPLEMCPATHGREEKS_H
#define SIMPLEMCPATHGREEKS_H

#include "SimpleMCPath.h"

/**
 * @brief Structure to hold Monte-Carlo pricing results and option Greeks
 * 
 * Contains the option price and the main Greeks: delta, gamma, vega, theta, rho.
 */
struct MCResults {
    double price = 0.0; ///< Option price
    double delta = 0.0; ///< Sensitivity to spot price
    double gamma = 0.0; ///< Second-order sensitivity to spot price
    double vega  = 0.0; ///< Sensitivity to volatility
    double theta = 0.0; ///< Sensitivity to time (negative convention)
    double rho   = 0.0; ///< Sensitivity to interest rate
};

/**
 * @brief Compute option price and Greeks using Monte-Carlo with pathwise central finite differences
 * 
 * This function uses the same random seed for all bumped calculations (CRN) to reduce
 * variance when estimating Greeks. Central finite differences are applied to compute
 * delta, gamma, vega, theta, and rho.
 * 
 * @param payoff The payoff object derived from PayOffLookback
 * @param expiry Time to maturity of the option
 * @param spot Current spot price of the underlying
 * @param vol Volatility of the underlying
 * @param r Risk-free interest rate
 * @param numPaths Number of Monte-Carlo paths
 * @param numSteps Number of steps per path
 * @param hS Spot bump size for finite differences (delta/gamma)
 * @param hV Volatility bump size for vega
 * @param hT Time bump size for theta
 * @param hR Rate bump size for rho
 * @param seed Seed for the random number generator (default: 5489)
 * @param useAntithetic If true, use antithetic variates (default: false)
 * @return MCResults Structure containing price and Greeks
 */
inline MCResults MonteCarloPathWithGreeks(
    const PayOffLookback& payoff,
    double expiry,
    double spot,
    double vol,
    double r,
    unsigned long numPaths,
    unsigned long numSteps,
    double hS,   ///< bump for spot
    double hV,   ///< bump for vol
    double hT,   ///< bump for expiry
    double hR,   ///< bump for rate
    unsigned long seed = 5489u,
    bool useAntithetic = false)
{
    MCResults res;
    
    // Base price
    res.price = SimpleMonteCarloPath(payoff, expiry, spot, vol, r, 
                                      numPaths, numSteps, seed, useAntithetic);
    
    // Delta: dP/dS
    double priceUpS   = SimpleMonteCarloPath(payoff, expiry, spot + hS, vol, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    double priceDownS = SimpleMonteCarloPath(payoff, expiry, spot - hS, vol, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    res.delta = (priceUpS - priceDownS) / (2.0 * hS);
    
    // Gamma: d²P/dS²
    res.gamma = (priceUpS - 2.0 * res.price + priceDownS) / (hS * hS);
    
    // Vega: dP/dσ
    double priceUpV   = SimpleMonteCarloPath(payoff, expiry, spot, vol + hV, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    double priceDownV = SimpleMonteCarloPath(payoff, expiry, spot, vol - hV, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    res.vega = (priceUpV - priceDownV) / (2.0 * hV);
    
    // Theta: dP/dT (negative convention: value lost as time passes)
    double expiryDown = (expiry > hT) ? expiry - hT : 1e-8;
    double priceUpT   = SimpleMonteCarloPath(payoff, expiry + hT, spot, vol, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    double priceDownT = SimpleMonteCarloPath(payoff, expiryDown, spot, vol, r, 
                                              numPaths, numSteps, seed, useAntithetic);
    res.theta = (priceDownT - priceUpT) / (2.0 * hT);
    
    // Rho: dP/dr
    double priceUpR   = SimpleMonteCarloPath(payoff, expiry, spot, vol, r + hR, 
                                              numPaths, numSteps, seed, useAntithetic);
    double priceDownR = SimpleMonteCarloPath(payoff, expiry, spot, vol, r - hR, 
                                              numPaths, numSteps, seed, useAntithetic);
    res.rho = (priceUpR - priceDownR) / (2.0 * hR);
    
    return res;
}

#endif // SIMPLEMCPATHGREEKS_H
