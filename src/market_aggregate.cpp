#include "market_aggregate.h"

MarketAggregate::MarketAggregate(
            std::string ticker, 
            std::unique_ptr<std::vector<MarketQuote>> marketQuotes) :
                ticker(ticker), 
                marketQuotes(std::move(marketQuotes)
                ){}

MarketAggregate::~MarketAggregate() = default;


