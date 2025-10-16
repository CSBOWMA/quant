#include <chrono>

#include "option_quote.h"
#include "stock_quote.h"

int main() {
    OptionQuote optionQuote = OptionQuote(24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));
    StockQuote stockQuote = StockQuote(24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));

    optionQuote.print();
    stockQuote.print(4);

    return 0;
}
