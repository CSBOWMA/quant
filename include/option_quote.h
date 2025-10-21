#ifndef OPTION_QUOTE_H
#define OPTION_QUOTE_H

#include <cstdint>
#include <chrono>
#include <string>

#include "market_quote.h"

class OptionQuote : public MarketQuote {

    private:
                                          
    public:
        OptionQuote(
                uint_fast32_t tradeCount, 
                uint_fast32_t volume,
                float volumeWeightedAveragePrice,
                float open,
                float close,
                float high,
                float low,
                std::chrono::milliseconds timestamp,
                std::chrono::milliseconds window
                ); 
        OptionQuote(const OptionQuote &optionQuote);
        OptionQuote(OptionQuote &&optionQuote) noexcept = default;  // Add this
        ~OptionQuote() = default;
        void print(int indent = 0);
};

#endif
