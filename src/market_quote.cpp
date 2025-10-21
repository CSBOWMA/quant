#include "market_quote.h"

#include <iostream>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <iomanip>

#include "option_utils.h"

MarketQuote::MarketQuote(
        uint_fast32_t tradeCount, 
        uint_fast32_t volume,
        float volumeWeightedAveragePrice,
        float open,
        float close,
        float high,
        float low,
        std::chrono::milliseconds timestamp,
        std::chrono::milliseconds window
        ) :
        tradeCount(tradeCount), 
        volume(volume),
        volumeWeightedAveragePrice(volumeWeightedAveragePrice),
        open(open),
        close(close),
        high(high),
        low(low),
        average(averagePrice()),
        timestamp(timestamp),
        window(window) {}

MarketQuote::MarketQuote(const MarketQuote &marketQuote) :  
        tradeCount(marketQuote.tradeCount), 
        volume(marketQuote.volume),
        volumeWeightedAveragePrice(marketQuote.volumeWeightedAveragePrice),
        open(marketQuote.open),
        close(marketQuote.close),
        high(marketQuote.high),
        low(marketQuote.low),
        average(marketQuote.average),  // Use the member, not recalculate
        timestamp(marketQuote.timestamp),
        window(marketQuote.window) {}

// Add move constructor
MarketQuote::MarketQuote(MarketQuote &&marketQuote) noexcept :  
        tradeCount(std::move(marketQuote.tradeCount)), 
        volume(std::move(marketQuote.volume)),
        volumeWeightedAveragePrice(std::move(marketQuote.volumeWeightedAveragePrice)),
        open(std::move(marketQuote.open)),
        close(std::move(marketQuote.close)),
        high(std::move(marketQuote.high)),
        low(std::move(marketQuote.low)),
        average(std::move(marketQuote.average)),
        timestamp(std::move(marketQuote.timestamp)),
        window(std::move(marketQuote.window)) {}


MarketQuote::~MarketQuote() {};

float MarketQuote::averagePrice() const {
    return (close+high+low)/3;  
}

uint_fast32_t MarketQuote::getTradeCount() const {return tradeCount;}
uint_fast32_t MarketQuote::getVolume() const {return volume;}
float MarketQuote::getVolumeWeightedAveragePrice() const {return volumeWeightedAveragePrice;}
float MarketQuote::getOpen() const {return open;}
float MarketQuote::getClose() const {return close;}
float MarketQuote::getHigh() const {return high;}
float MarketQuote::getLow() const {return low;}         
float MarketQuote::getAverage() const {return average;}
std::chrono::milliseconds MarketQuote::getTimestamp() const {return timestamp;}  
std::chrono::milliseconds MarketQuote::getWindow() const {return window;}

void MarketQuote::print(int indent) {

    
    std::string indStr(indent, ' ');
    std::streamsize originalPrecision = std::cout.precision();
    std::ios::fmtflags originalFlags = std::cout.flags();

    std::cout
        << std::setprecision(2)
        << std::fixed
        << indStr << "Trade Count: "                    << this->tradeCount << '\n'
        << indStr << "Volume: "                         << this->volume << '\n'
        << indStr << "Volume Weighted Average Price: $" << this->volumeWeightedAveragePrice << '\n'
        << indStr << "Open: $"                          << this->open << '\n'
        << indStr << "Close: $"                         << this->close << '\n'
        << indStr << "High: $"                          << this->high << '\n'
        << indStr << "Low: $"                           << this->low << '\n'
        << indStr << "Average: $"                       << this->average << '\n'
        << indStr << "Timestamp: "                      << OptionUtils::millisToDateString(timestamp) << '\n'
        << indStr << "Window: "                         << OptionUtils::millisToDateString(window) << '\n'
        << std::flush;

    std::cout << std::setprecision(originalPrecision);
    std::cout.flags(originalFlags);
}
