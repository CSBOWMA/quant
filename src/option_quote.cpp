#include "option_quote.h"

OptionQuote::OptionQuote(
                uint_fast32_t tradeCount, 
                uint_fast32_t volume,
                float volumeWeightedAveragePrice,
                float open,
                float close,
                float high,
                float low,
                std::chrono::milliseconds timestamp,
                std::chrono::milliseconds window
                ) : MarketQuote(tradeCount, volume, volumeWeightedAveragePrice, open, close, high, low, timestamp, window) {}
OptionQuote::OptionQuote(const OptionQuote &optionQuote) : MarketQuote(optionQuote) {}

void OptionQuote::print(int indent) {
    MarketQuote::print(indent);
}
