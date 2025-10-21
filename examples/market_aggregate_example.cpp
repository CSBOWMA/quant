#include "stock_aggregate.h"
#include "option_aggregate.h"
#include "option_quote.h"

#include <random>
#include <memory>


int main() {

    std::unique_ptr<std::vector<OptionQuote>> optionData = std::make_unique<std::vector<OptionQuote>>();
    std::unique_ptr<std::vector<StockQuote>> stockData = std::make_unique<std::vector<StockQuote>>();

    srand(time(NULL));
    
    int optionTradecount = 2131;
    int optionVolume = 16533;
    float optionVWA = 0.1092;
    float optionOpen = 0.12;
    float optionClose = 0.05;
    float optionHigh = 0.20;
    float optionLow = 0.04;

    
    int stockTradecount = 2131;
    int stockVolume = 16533;
    float stockVWA = 247.60;
    float stockOpen = 247.53;
    float stockClose = 247.88;
    float stockHigh = 248.20;
    float stockLow = 247.35;

    std::chrono::milliseconds timestamp = std::chrono::milliseconds(1760558400000);
    std::chrono::milliseconds window = std::chrono::milliseconds(1000*60*30*13);
    std::chrono::milliseconds day = std::chrono::milliseconds(1000*60*60*24);

    for (int i = 0; i < 5; i++) {
        optionData->emplace_back(optionTradecount, optionVolume, optionVWA, optionOpen, optionClose, optionHigh, optionLow, timestamp, window);
        stockData->emplace_back(stockTradecount, stockVolume, stockVWA, stockOpen, stockClose, stockHigh, stockLow, timestamp, window);
         
        
        optionVolume = rand()%20000+10000;
        optionTradecount = optionVolume/(5+rand()%15);
        optionOpen = std::max(optionData->at(i).getClose()+.05-(rand()%11)/100.0, 0.0);
        optionClose = std::max(optionOpen+0.05-(rand()%11)/100.0, 0.0);
        optionHigh = std::max(optionOpen, optionClose) + (rand()%5)/100.0;
        optionLow = std::max(std::min(optionOpen, optionClose) - (rand()%5)/100.0, 0.0);
        optionVWA = (optionClose+optionHigh+optionLow)/3.0*(1+((rand()%10)/100.0));


        stockVolume = rand()%20000+10000;
        stockTradecount = stockVolume/(5+rand()%15);
        stockOpen = std::max(stockData->at(i).getClose()+.50-(rand()%101)/100.0, 0.0);
        stockClose = std::max(stockOpen+0.50-(rand()%101)/100.0, 0.0);
        stockHigh = std::max(stockOpen, stockClose) + (rand()%20)/100.0;
        stockLow = std::max(std::min(stockOpen, stockClose) - (rand()%20)/100.0, 0.0);
        stockVWA = (stockClose+stockHigh+optionLow)/3.0*(1+((rand()%10)/100.0));

        timestamp = timestamp+day;
    }

    OptionAggregate optionAggregate = OptionAggregate("AAPL251031C00250000", std::move(optionData));
    StockAggregate stockAggregate = StockAggregate("AAPL", std::move(stockData));
    
    optionAggregate.print();
    stockAggregate.print();

    return 0;
}
