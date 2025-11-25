#ifndef RANDOM_HPP
#define RANDOM_HPP


#include <random>


// Simple wrapper around std::mt19937 and std::normal_distribution
struct RNG {
	using engine_t = std::mt19937;
	engine_t engine;
	std::normal_distribution<double> norm;


	explicit RNG(unsigned long seed = 5489u) : engine(static_cast<unsigned int>(seed)), norm(0.0, 1.0) {}


	double Normal() {
		return norm(engine);
	}
};


#endif // RANDOM_H