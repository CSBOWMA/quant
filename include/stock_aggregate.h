#ifndef STOCK_AGGREGATE_H
#define STOCK_AGGREGATE_H

#include <memory>
#include <vector>

#include "stock_quote.h"

class StockAggregate {

    private:    
        std::string ticker; 
        std::unique_ptr<std::vector<StockQuote>> stockQuotes; 

    public:

        StockAggregate(std::string ticker, std::unique_ptr<std::vector<StockQuote>> stockQuotes); 
        
        ~StockAggregate() = default;

        void print(int indent = 0);

};


#endif
