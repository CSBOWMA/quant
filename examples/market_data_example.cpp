#include <chrono>

#include <memory>
#include "option_data.h"
#include "stock_data.h"

int main() {
    OptionData optionData = OptionData("AAPL251031C00250000", 2131, 16553, 0.1092, 0.12, 0.05, 0.20, 0.04, std::chrono::milliseconds(1760558400000), std::chrono::milliseconds(1759327200000));
    StockData stockData = StockData("AAPL", 24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));

    optionData.print();
    stockData.print();

    return 0;
}
