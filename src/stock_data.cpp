#include "stock_data.h"

StockData::StockData(
                uint_fast32_t tradeCount, 
                uint_fast32_t volume,
                float volumeWeightedAveragePrice,
                float open,
                float close,
                float high,
                float low,
                std::chrono::milliseconds timestamp,
                std::chrono::milliseconds window
                ) : MarketData(tradeCount, volume, volumeWeightedAveragePrice, open, close, high, low, timestamp, window) {}

void StockData::print(int indent) {
    MarketData::print(indent);
}

