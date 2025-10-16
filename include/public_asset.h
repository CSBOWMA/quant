#ifndef ASSET_H
#define ASSET_H

#include <string>
#include <memory> 

#include <market_data.h>

class PublicAsset {
  
    protected:
    std::string ticker; 
    std::unique_ptr<MarketData> marketData; 

    PublicAsset(std::string ticker, MarketData &marketData);
    PublicAsset(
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

    void print(int indent);
    public:
    virtual ~PublicAsset() = 0; 
};


#endif
