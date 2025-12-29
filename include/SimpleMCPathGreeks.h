#ifndef SIMPLEMCPATHGREEKS_H
#define SIMPLEMCPATHGREEKS_H

#include "SimpleMCPath.h"

// Structure to hold MC pricing results and Greeks
struct MCResults {
    double price = 0.0;
    double delta = 0.0;
    double gamma = 0.0;
    double vega  = 0.0;
    double theta = 0.0;
    double rho   = 0.0;
};

// Compute price and Greeks using central finite differences with CRN
// Same seed ensures identical gaussian sequences for stable differences
MCResults MonteCarloPathWithGreeks(
    const PayOffLookback& payoff,
    double expiry,
    double spot,
    double vol,
    double r,
    unsigned long numPaths,
    unsigned long numSteps,
    double hS,   // bump for spot
    double hV,   // bump for vol
    double hT,   // bump for expiry
    double hR,   // bump for rate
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
