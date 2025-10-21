#include "stock_data.h"

#include <iostream>
#include <iomanip>

StockData::StockData(std::string ticker, std::unique_ptr<StockQuote> stockQuote): MarketData(
        ticker,
        std::move(stockQuote)
        ) {} 

StockData::StockData( 
        std::string ticker, 
        uint_fast32_t tradeCount, 
        uint_fast32_t volume,
        float volumeWeightedAveragePrice,
        float open,
        float close,
        float high,
        float low,
        std::chrono::milliseconds timestamp,
        std::chrono::milliseconds window
        ) : MarketData(
            ticker,
            std::make_unique<StockQuote>(
                tradeCount,
                volume,
                volumeWeightedAveragePrice,
                open,
                close,
                high,
                low,
                timestamp,
                window
                )
            ) {}

void StockData::print(int indent) {

    
    std::string indStr(indent, ' ');
    std::streamsize originalPrecision = std::cout.precision();
    std::ios::fmtflags originalFlags = std::cout.flags();

    std::cout
      << indStr << "Ticker: " << ticker << '\n'
      ;
    marketQuote->print(indent+2);
}
