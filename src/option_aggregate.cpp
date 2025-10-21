#include "option_aggregate.h"

#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#include "option_utils.h"

OptionAggregate::OptionAggregate(std::string ticker, std::unique_ptr<std::vector<OptionQuote>> optionQuotes) :
    ticker(ticker),
    expiration(OptionUtils::expirationFromTicker(ticker)),
    strikePrice(OptionUtils::strikePriceFromTicker(ticker)),
    optionType(OptionUtils::optionTypeFromTicker(ticker)),
    optionQuotes(std::move(optionQuotes))
    {}


void OptionAggregate::print(int indent) {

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
        << indStr << "expiration Date: " << OptionUtils::millisToDateString(expiration) << '\n';

    std::cout << std::setprecision(originalPrecision);
    std::cout.flags(originalFlags);

    for (OptionQuote sq: *optionQuotes) {
        sq.print(indent+2);
    }
}
