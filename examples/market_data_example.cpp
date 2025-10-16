#include <chrono>

#include "option_data.h"
#include "stock_data.h"

int main() {
    OptionData optionData = OptionData(24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));
    StockData stockData = StockData(24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));

    optionData.print();
    stockData.print(4);

    return 0;
}
