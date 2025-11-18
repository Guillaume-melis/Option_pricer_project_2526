#include "LookBackOption.hpp"
#include "LookBackPayoff.hpp"
#include "MarketData.hpp"
#include "Pricer.hpp"

#include <iostream>


int main()
{
    // --- LookBack Call Option ---
    auto lookback_payoff = std::make_shared<LookBackPayoff>(OptionType::Call);
    LookBackOption lookback_call(0.0, 1.0, OptionType::Call, lookback_payoff, LookBackOption::LookBackType::FloatingStrike);

    MarketData market(0.05, 100.0, 0.2);

    Pricer<LookBackOption> pricer_lookback(lookback_call, market);

    std::cout << "Lookback Call Option Price (MC) : " << pricer_lookback.get_price() << std::endl;

    return 0;
}