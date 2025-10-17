#include "market_data.h"

#include <string>
#include <memory>
#include <chrono>

#include <market_data.h>

MarketData::MarketData(std::string ticker, std::unique_ptr<MarketQuote> marketQuote): 
    ticker(ticker),
    marketQuote(std::move(marketQuote))
    {}

MarketData::~MarketData() = default;
