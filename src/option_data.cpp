#include "option_data.h"

#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

OptionData::OptionData(std::string ticker, std::unique_ptr<OptionQuote> optionQuote) : 
    expiration(expirationFromTicker(ticker)), 
    strikePrice(strikePriceFromTicker(ticker)),
    optionType(optionTypeFromTicker(ticker)), 
    MarketData(
            ticker,
            std::move(optionQuote)
            ) {} 

OptionData::OptionData( 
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
        ) :
    expiration(expirationFromTicker(ticker)), 
    strikePrice(strikePriceFromTicker(ticker)),
    optionType(optionTypeFromTicker(ticker)), 
    MarketData(
            ticker,
            std::make_unique<OptionQuote>(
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

std::chrono::milliseconds OptionData::expirationFromTicker(std::string ticker) {
    // Standard OCC format: SYMBOL[6 digits date][C/P][8 digits strike]
    // Example: AAPL230120C00150000
    
    // Regex to match option ticker format
    std::regex pattern(R"(^([A-Z]+)(\d{6})([CP])(\d{8})$)");
    std::smatch matches;
    
    if (!std::regex_match(ticker, matches, pattern)) {
        throw std::invalid_argument("Invalid option ticker format: " + ticker);
    }
    
    // Extract the date portion (YYMMDD)
    std::string dateStr = matches[2].str();
    
    // Parse YYMMDD
    int year = std::stoi(dateStr.substr(0, 2)) + 2000;  // YY -> 20YY
    int month = std::stoi(dateStr.substr(2, 2));
    int day = std::stoi(dateStr.substr(4, 2));
    
    // Validate date components
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        throw std::invalid_argument("Invalid date in ticker: " + ticker);
    }
    
    // Create tm struct for the expiration date (at market close, typically 4:00 PM ET)
    std::tm timeinfo = {};
    timeinfo.tm_year = year - 1900;  // years since 1900
    timeinfo.tm_mon = month - 1;      // months since January (0-11)
    timeinfo.tm_mday = day;
    timeinfo.tm_hour = 16;            // 4:00 PM (market close)
    timeinfo.tm_min = 0;
    timeinfo.tm_sec = 0;
    timeinfo.tm_isdst = -1;           // let mktime determine DST
    
    // Convert to time_t
    std::time_t expiration_time = std::mktime(&timeinfo);
    
    if (expiration_time == -1) {
        throw std::runtime_error("Failed to convert expiration date");
    }
    
    // Convert to milliseconds since epoch
    auto duration = std::chrono::system_clock::from_time_t(expiration_time)
                        .time_since_epoch();
    
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration);
}

float OptionData::strikePriceFromTicker(std::string ticker) {
    
    std::regex pattern(R"(^([A-Z]+)(\d{6})([CP])(\d{8})$)");
    std::smatch matches;
    
    if (!std::regex_match(ticker, matches, pattern)) {
        throw std::invalid_argument("Invalid option ticker format: " + ticker);
    }
    
    // Extract strike price (last 8 digits)
    std::string strikeStr = matches[4].str();
    
    // Convert to float and divide by 1000
    float strikePrice = std::stof(strikeStr) / 1000.0f;
    
    return strikePrice;
}

OptionType OptionData::optionTypeFromTicker(std::string ticker) {
    
    std::regex pattern(R"(^([A-Z]+)(\d{6})([CP])(\d{8})$)");
    std::smatch matches;
    
    if (!std::regex_match(ticker, matches, pattern)) {
        throw std::invalid_argument("Invalid option ticker format: " + ticker);
    }
    
    //Extract option type character (C or P)
    std::string typeChar = matches[3].str();
    
    if (typeChar == "C") {
        return OptionType::CALL;
    } else if (typeChar == "P") {
        return OptionType::PUT;
    } else {
        //This shouldn't happen if regex is correct
        throw std::invalid_argument("Invalid option type in ticker: " + typeChar);
    }
}

std::string OptionData::millisToDateString(std::chrono::milliseconds ms) {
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

void OptionData::print(int indent) {

    std::string indStr(indent, ' ');
    std::streamsize originalPrecision = std::cout.precision();
    std::ios::fmtflags originalFlags = std::cout.flags();
    
    std::string optionTypeString;

    switch (optionType) {
        case OptionType::CALL:
            optionTypeString = "Call";
        break;
        case OptionType::PUT:
            optionTypeString = "Put";
    }

    std::cout
        << std::setprecision(2)
        << std::fixed
        << indStr << "Ticker: " << ticker << '\n'
        << indStr << "Option Type: " << optionTypeString << '\n' 
        << indStr << "Strike Price: " << strikePrice << '\n'
        << indStr << "expiration Date: " << millisToDateString(expiration) << '\n';

    std::cout << std::setprecision(originalPrecision);
    std::cout.flags(originalFlags);

    marketQuote->print(indent+2);
}
