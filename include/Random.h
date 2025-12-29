#ifndef RANDOM_H
#define RANDOM_H

#include <random>

// Simple wrapper around std::mt19937 and std::normal_distribution
class RNG {
public:
    explicit RNG(unsigned long seed = 5489u) 
        : engine_(static_cast<unsigned int>(seed)), 
          normal_(0.0, 1.0) {}
    
    double Normal() { return normal_(engine_); }
    
    void SetSeed(unsigned long seed) { 
        engine_.seed(static_cast<unsigned int>(seed)); 
    }

private:
    std::mt19937 engine_;
    std::normal_distribution<double> normal_;
};

#endif // RANDOM_H
