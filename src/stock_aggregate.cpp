#include "stock_aggregate.h"

#include "iostream"
#include "iomanip"
#include <optional>


StockAggregate::StockAggregate(
        std::string ticker,
        std::unique_ptr<std::vector<StockQuote>> stockQuotes):
        ticker(ticker),
        stockQuotes(std::move(stockQuotes))
        {} 

void StockAggregate::print(int indent) {

    std::string indStr(indent, ' ');
    std::streamsize originalPrecision = std::cout.precision();
    std::ios::fmtflags originalFlags = std::cout.flags(); 

    std::cout
        << std::setprecision(2)
        << std::fixed
        << indStr << "Ticker: " << ticker << '\n'
        ;

    std::cout << std::setprecision(originalPrecision);
    std::cout.flags(originalFlags);

    for (StockQuote sq: *stockQuotes) {
        sq.print(indent+2);
    }
}

