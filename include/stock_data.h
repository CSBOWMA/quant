#ifndef STOCK_DATA_H
#define STOCK_DATA_H

#include <cstdint>
#include <chrono>
#include <string>

#include "market_data.h"

class StockData : public MarketData {

    private:

    public:
        StockData(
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

        ~StockData();
        void print(int index = 0);
};



#endif
