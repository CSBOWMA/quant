#ifndef OPTION_DATA_H
#define OPTION_DATA_H

#include <cstdint>
#include <chrono>
#include <string>

#include "market_data.h"

class OptionData : public MarketData {

    private:
                                          
    public:
        OptionData(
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
        ~OptionData();
        void print(int indent = 0);
};

#endif
