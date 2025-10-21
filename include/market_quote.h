#ifndef MARKET_QUOTE_H
#define MARKET_QUOTE_H

#include <cstdint>
#include <chrono>
#include <string>

class MarketQuote {

    protected:
        const uint_fast32_t tradeCount; //number of trades
        const uint_fast32_t volume; //amount of asset exchanged
        //average price for a period weighted by volume
        const float volumeWeightedAveragePrice;
        const float open; //value at start of window
        const float close; //value at end of window
        const float high; //highest value in window
        const float low; //lowest value in window
        const float average; //average price
        //the unix time stamp marking the start of the window, in milliseconds
        const std::chrono::milliseconds timestamp;  
        const std::chrono::milliseconds window; //the size of the window in milliseconds
                                          
        MarketQuote(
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
    MarketQuote(const MarketQuote &marketQuote); 
    MarketQuote(MarketQuote &&marketQuote) noexcept;       MarketQuote(MarketQuote &marketQuote);

    public:
        uint_fast32_t getTradeCount() const;
        uint_fast32_t getVolume() const;
        float getVolumeWeightedAveragePrice() const;
        float getOpen() const; 
        float getClose() const;
        float averagePrice() const;
        float getHigh() const;    
        float getLow() const;         
        float getAverage() const;
        std::chrono::milliseconds getTimestamp() const;  
        std::chrono::milliseconds getWindow() const;

        MarketQuote() = delete;
        virtual ~MarketQuote() = 0;

        void print(int indent = 0);

};

#endif
