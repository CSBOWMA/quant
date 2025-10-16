#include <chrono>

#include "market_data.h"

int main() {
    MarketData data = MarketData(24, 30, 2.4, 44, 45, 46, 43, std::chrono::milliseconds(1759327200000), std::chrono::milliseconds(1759327200000));

    data.print();
    data.print(4);

    return 0;
}
