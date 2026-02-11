#ifndef LOOKBACK_ANALYTIC_H
#define LOOKBACK_ANALYTIC_H

#include <cmath>
#include <stdexcept>

/**
 * @brief Cumulative distribution function (CDF) of the standard normal distribution
 * 
 * Uses the error function to compute the CDF of a standard normal variable.
 * 
 * @param x The value at which to evaluate the CDF
 * @return double The probability that a standard normal variable is less than x
 */
inline double NormCDF(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

/**
 * @brief Analytic price of a floating-strike lookback call option (Black-Scholes, continuous monitoring)
 * 
 * Computes the price of a floating-strike lookback call option using the 
 * standard Black-Scholes formula with continuous monitoring.  
 * The floating strike is the minimum price of the underlying over the life of the option.
 * 
 * @param S Current spot price of the underlying
 * @param H Historic minimum of the underlying (at t=0, usually H = S)
 * @param tau Time to maturity (in years)
 * @param sigma Volatility of the underlying
 * @param r Risk-free interest rate (must be non-zero)
 * @return double Price of the floating-strike lookback call
 * @throws std::invalid_argument if any parameter is non-positive
 * @throws std::domain_error if r is zero (formula not valid)
 */
inline double LookbackFloatingCall(double S, double H, double tau, double sigma, double r) {
    if (S <= 0.0 || H <= 0.0 || tau <= 0.0 || sigma <= 0.0)
        throw std::invalid_argument("Invalid input: all parameters must be positive");
    
    if (std::abs(r) < 1e-12)
        throw std::domain_error("Rate r must be non-zero for analytic formula");
    
    double sqrtTau = std::sqrt(tau);
    double a1 = (std::log(S / H) + (r + 0.5 * sigma * sigma) * tau) / (sigma * sqrtTau);
    double a2 = a1 - sigma * sqrtTau;
    double a3 = a1 - 2.0 * r * sqrtTau / sigma;
    
    double powTerm = std::pow(H / S, 2.0 * r / (sigma * sigma));
    double pref = (S * sigma * sigma) / (2.0 * r);
    
    return S * NormCDF(a1)
         - H * std::exp(-r * tau) * NormCDF(a2)
         - pref * (NormCDF(-a1) - std::exp(-r * tau) * powTerm * NormCDF(-a3));
}

/**
 * @brief Analytic price of a floating-strike lookback put option (Black-Scholes, continuous monitoring)
 * 
 * Computes the price of a floating-strike lookback put option using the 
 * standard Black-Scholes formula with continuous monitoring.  
 * The floating strike is the maximum price of the underlying over the life of the option.
 * 
 * @param S Current spot price of the underlying
 * @param H Historic maximum of the underlying (at t=0, usually H = S)
 * @param tau Time to maturity (in years)
 * @param sigma Volatility of the underlying
 * @param r Risk-free interest rate (must be non-zero)
 * @return double Price of the floating-strike lookback put
 * @throws std::invalid_argument if any parameter is non-positive
 * @throws std::domain_error if r is zero (formula not valid)
 */
inline double LookbackFloatingPut(double S, double H, double tau, double sigma, double r) {
    if (S <= 0.0 || H <= 0.0 || tau <= 0.0 || sigma <= 0.0)
        throw std::invalid_argument("Invalid input: all parameters must be positive");
    
    if (std::abs(r) < 1e-12)
        throw std::domain_error("Rate r must be non-zero for analytic formula");
    
    double sqrtTau = std::sqrt(tau);
    double a1 = (std::log(S / H) + (r + 0.5 * sigma * sigma) * tau) / (sigma * sqrtTau);
    double a2 = a1 - sigma * sqrtTau;
    double a3 = a1 - 2.0 * r * sqrtTau / sigma;
    
    double powTerm = std::pow(H / S, 2.0 * r / (sigma * sigma));
    double pref = (S * sigma * sigma) / (2.0 * r);
    
    return -S * NormCDF(-a1)
         + H * std::exp(-r * tau) * NormCDF(-a2)
         + pref * (NormCDF(a1) - std::exp(-r * tau) * powTerm * NormCDF(a3));
}

#endif // LOOKBACK_ANALYTIC_H
