#ifndef RANDOM_H
#define RANDOM_H

#include <random>

/**
 * @brief Simple random number generator wrapper
 * 
 * RNG is a lightweight wrapper around the standard C++ Mersenne Twister engine
 * (`std::mt19937`) and a standard normal distribution (`std::normal_distribution<double>`).
 * It provides methods to generate standard normal random numbers and set the seed.
 */
class RNG {
public:
    /**
     * @brief Construct a new RNG object
     * 
     * Initializes the Mersenne Twister engine with the given seed (default: 5489)
     * and prepares a standard normal distribution (mean 0, std 1).
     * 
     * @param seed Seed for the random number generator
     */
    explicit RNG(unsigned long seed = 5489u) 
        : engine_(static_cast<unsigned int>(seed)), 
          normal_(0.0, 1.0) {}

    /**
     * @brief Generate a standard normal random number
     * 
     * @return double A random number drawn from N(0,1)
     */
    double Normal() { return normal_(engine_); }

    /**
     * @brief Set the seed of the random number generator
     * 
     * Resets the internal engine with a new seed, which allows reproducible simulations.
     * 
     * @param seed New seed for the generator
     */
    void SetSeed(unsigned long seed) { 
        engine_.seed(static_cast<unsigned int>(seed)); 
    }

private:
    std::mt19937 engine_;                  ///< Mersenne Twister pseudo-random number engine
    std::normal_distribution<double> normal_; ///< Standard normal distribution
};

#endif // RANDOM_H
