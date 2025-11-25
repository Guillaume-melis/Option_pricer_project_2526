#ifndef PAYOFF_LOOKBACK_HPP
#define PAYOFF_LOOKBACK_HPP


#include <algorithm>


template <typename T>
class PayOffLookback {
public:
	virtual T operator()(T spotAtMaturity, T minSpot, T maxSpot) const = 0;
	virtual ~PayOffLookback() {}
};


// lookback call
template <typename T>
class PayOffLookbackCall : public PayOffLookback<T> {
public:
	virtual T operator()(T spotAtMaturity, T minSpot, T maxSpot) const override {
		(void)maxSpot;
		return spotAtMaturity - minSpot;
	}
};


// lookback put
template <typename T>
class PayOffLookbackPut : public PayOffLookback<T> {
public:
	virtual T operator()(T spotAtMaturity, T minSpot, T maxSpot) const override {
		(void)minSpot;
		return maxSpot - spotAtMaturity;
	}
};


#endif 