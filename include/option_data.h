#ifndef OPTION_DATA_H
#define OPTION_DATA_H

#include "market_data.h"
#include "option_quote.h"

enum class OptionType {
    CALL,
    PUT
};

class OptionData : public MarketData {

    private:
        std::chrono::milliseconds expiration;
        float strikePrice;
        OptionType optionType;

    std::chrono::milliseconds expirationFromTicker(std::string ticker);
    float strikePriceFromTicker(std::string ticker);
    OptionType optionTypeFromTicker(std::string ticker);
    std::string millisToDateString(std::chrono::milliseconds ms);

    public:

        OptionData(std::string ticker, std::unique_ptr<OptionQuote> StockQuote); 
        OptionData( 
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
        ~OptionData() = default;

};


#endif
