#ifndef SIMPLEMCPATHGREEKS_H
#define SIMPLEMCPATHGREEKS_H


#include "SimpleMCPath.h"
#include <limits>


struct MCResults {
	double price = 0.0;
	double delta = 0.0;
	double gamma = 0.0;
	double vega = 0.0;
	double theta = 0.0;
	double rho = 0.0;
};


template <typename T, typename PayOffLookbackType>
MCResults MonteCarloPathWithGreeks(const PayOffLookbackType& thePayOff,
	T Expiry,
	T Spot,
	T Vol,
	T r,
	unsigned long NumberOfPaths,
	unsigned long NumberOfSteps,
	T hS,
	T hV,
	T hT,
	T hR,
	unsigned long seed = 5489u,
	bool useAntithetic = false)
{
	MCResults res;


	// price de base
	res.price = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot, Vol, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);


	// Delta
	T priceUpS = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot + hS, Vol, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	T priceDownS = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot - hS, Vol, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	res.delta = (priceUpS - priceDownS) / (static_cast<T>(2.0) * hS);


	// Gamma
	res.gamma = (priceUpS - static_cast<T>(2.0) * res.price + priceDownS) / (hS * hS);


	// Vega
	T priceUpV = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot, Vol + hV, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	T priceDownV = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot, Vol - hV, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	res.vega = (priceUpV - priceDownV) / (static_cast<T>(2.0) * hV);


	// Theta
	T ExpiryDown = (Expiry > hT) ? Expiry - hT : static_cast<T>(1e-8);
	T priceUpT = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry + hT, Spot, Vol, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	T priceDownT = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, ExpiryDown, Spot, Vol, r, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	res.theta = (priceDownT - priceUpT) / (static_cast<T>(2.0) * hT);


	// Rho
	T priceUpR = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot, Vol, r + hR, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	T priceDownR = SimpleMonteCarloPath<T, PayOffLookbackType>(thePayOff, Expiry, Spot, Vol, r - hR, NumberOfPaths, NumberOfSteps, seed, useAntithetic);
	res.rho = (priceUpR - priceDownR) / (static_cast<T>(2.0) * hR);


	return res;
}


#endif