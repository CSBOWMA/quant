#include "market_quote.h"

#include <iostream>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <iomanip>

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

MarketQuote::MarketQuote(MarketQuote &marketQuote) :  
        tradeCount(marketQuote.tradeCount), 
        volume(marketQuote.volume),
        volumeWeightedAveragePrice(marketQuote.volumeWeightedAveragePrice),
        open(marketQuote.open),
        close(marketQuote.close),
        high(marketQuote.high),
        low(marketQuote.low),
        average(marketQuote.averagePrice()),
        timestamp(marketQuote.timestamp),
        window(marketQuote.window) {}

MarketQuote::~MarketQuote() {};

float MarketQuote::averagePrice() const {
    return (close+high+low)/3;  
}


std::string MarketQuote::millisToDateString(std::chrono::milliseconds ms) {
    //Convert milliseconds to a time_point
    auto tp = std::chrono::system_clock::time_point(ms);
    
    //Convert to time_t for standard time formatting
    auto time_t_val = std::chrono::system_clock::to_time_t(tp);
    
    //Get broken-down time (use gmtime for UTC or localtime for local time)
    std::tm tm = *std::gmtime(&time_t_val);
    
    //Extract the milliseconds component
    auto millis = ms.count() % 1000;
    
    //Format the string
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << millis;
    
    return oss.str();
}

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
        << indStr << "Timestamp: "                      << millisToDateString(timestamp) << '\n'
        << indStr << "Window: "                         << millisToDateString(window) << '\n'
        << std::flush;

    std::cout << std::setprecision(originalPrecision);
    std::cout.flags(originalFlags);
}
