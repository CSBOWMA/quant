#ifndef MARKET_AGGREGATE_H
#define MARKET_AGGREGATE_H

#include <string>
#include <memory> 
#include <chrono>
#include <vector>

#include <market_quote.h>

class MarketAggregate {
  
    protected:
    std::string ticker; 
    std::unique_ptr<std::vector<MarketQuote>> marketQuotes; 

    MarketAggregate(std::string ticker, std::unique_ptr<std::vector<MarketQuote>> marketQuotes);

    void virtual print(int indent) = 0;
    public:
    virtual ~MarketAggregate() = 0; 
};


#endif
