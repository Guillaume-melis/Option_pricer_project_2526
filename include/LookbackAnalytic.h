#ifndef LOOKBACK_ANALYTIC_H
#define LOOKBACK_ANALYTIC_H

#include <cmath>
#include <stdexcept>

// Standard normal CDF using error function
inline double NormCDF(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

// Analytic floating-strike lookback call price (Black-Scholes, continuous monitoring)
// S     : current spot price
// H     : historic minimum (at t=0, H = S)
// tau   : time to maturity
// sigma : volatility
// r     : risk-free rate (must be non-zero)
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

// Analytic floating-strike lookback put price (Black-Scholes, continuous monitoring)
// S     : current spot price
// H     : historic maximum (at t=0, H = S)
// tau   : time to maturity
// sigma : volatility
// r     : risk-free rate (must be non-zero)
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
