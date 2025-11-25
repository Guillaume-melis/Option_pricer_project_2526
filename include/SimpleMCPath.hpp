#ifndef SIMPLEMCPATH_HPP
#define SIMPLEMCPATH_HPP


#include "Random.h"
#include <cmath>


template <typename T, typename PayOffLookbackType>
T SimpleMonteCarloPath(const PayOffLookbackType& thePayOff,
	T Expiry,
	T Spot,
	T Vol,
	T r,
	unsigned long NumberOfPaths,
	unsigned long NumberOfSteps,
	unsigned long seed = 5489u,
	bool useAntithetic = false)
{
	const T dt = Expiry / static_cast<T>(NumberOfSteps);
	const T drift = (r - static_cast<T>(0.5) * Vol * Vol) * dt;
	const T volSqrtDt = Vol * std::sqrt(dt);


	RNG rng(seed);


	T runningSum = static_cast<T>(0.0);


	for (unsigned long i = 0; i < NumberOfPaths; ++i)
	{
		// If antithetic is used, one gaussian and son negatif
		if (useAntithetic) {
			// First path (gaussian sequence)
			T thisSpot = Spot;
			T minSpot = Spot;
			T maxSpot = Spot;


			// Stock le gaussien path pour après
			std::vector<T> gaussVec;
			gaussVec.reserve(NumberOfSteps);


			for (unsigned long step = 0; step < NumberOfSteps; ++step)
			{
				T g = static_cast<T>(rng.Normal());
				gaussVec.push_back(g);
				thisSpot = thisSpot * std::exp(drift + volSqrtDt * g);
				if (thisSpot < minSpot) minSpot = thisSpot;
				if (thisSpot > maxSpot) maxSpot = thisSpot;
			}


			T payoff1 = thePayOff(thisSpot, minSpot, maxSpot);


			// Antithetic path: take -gaussVect et faire la même chose
			T thisSpot2 = Spot;
			T minSpot2 = Spot;
			T maxSpot2 = Spot;
			for (unsigned long step = 0; step < NumberOfSteps; ++step)
			{
				T g = -gaussVec[step];
				thisSpot2 = thisSpot2 * std::exp(drift + volSqrtDt * g);
				if (thisSpot2 < minSpot2) minSpot2 = thisSpot2;
				if (thisSpot2 > maxSpot2) maxSpot2 = thisSpot2;
			}


			T payoff2 = thePayOff(thisSpot2, minSpot2, maxSpot2);


			runningSum += (payoff1 + payoff2) / static_cast<T>(2.0);
		}
		else {
			T thisSpot = Spot;
			T minSpot = Spot;
			T maxSpot = Spot;

			for (unsigned long step = 0; step < NumberOfSteps; ++step)
			{
				T g = static_cast<T>(rng.Normal());
				thisSpot = thisSpot * std::exp(drift + volSqrtDt * g);
				if (thisSpot < minSpot) minSpot = thisSpot;
				if (thisSpot > maxSpot) maxSpot = thisSpot;
			}

			T payoff = thePayOff(thisSpot, minSpot, maxSpot);
			runningSum += payoff;
		}
	}

	// Actualisation et moyenne
	return std::exp(-r * Expiry) * runningSum / static_cast<T>(NumberOfPaths);
}


#endif