#ifndef MARKET_DATA_H
#define MARKET_DATA_H

#include <string>
#include <memory> 
#include <chrono>

#include <market_quote.h>

class MarketData {
  
    protected:
    std::string ticker; 
    std::unique_ptr<MarketQuote> marketQuote; 

    MarketData(std::string ticker, std::unique_ptr<MarketQuote> marketQuote);

    void virtual print(int indent) = 0;
    public:
    virtual ~MarketData() = 0; 
};


#endif
