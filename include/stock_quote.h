#ifndef STOCK_QUOTE_H
#define STOCK_QUOTE_H

#include <cstdint>
#include <chrono>
#include <string>

#include "market_quote.h"

class StockQuote : public MarketQuote {

    private:

    public:
        StockQuote(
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
        StockQuote(const StockQuote &stockQuote);
        StockQuote(StockQuote &&stockQuote) noexcept = default;
                                                                 
        ~StockQuote() = default;
        void print(int index = 0);
};



#endif
