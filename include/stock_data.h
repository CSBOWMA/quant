#ifndef STOCK_DATA_H
#define STOCK_DATA_H

#include "market_data.h"
#include "stock_quote.h"

class StockData : public MarketData {

    private:
        
    public:

        StockData(std::string ticker, std::unique_ptr<StockQuote> StockQuote); 
        StockData( 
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
                );
        void print(int indent = 0) override;
        ~StockData() = default;

};


#endif
