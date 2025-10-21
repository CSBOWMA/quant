#ifndef OPTION_AGGREGATE_H
#define OPTION_AGGREGATE_H

#include <memory>
#include <vector>

#include "option_quote.h"
#include "option_type.h"

class OptionAggregate {

    private:
        std::string ticker;
        std::chrono::milliseconds expiration;
        float strikePrice;
        OptionType optionType;
        std::unique_ptr<std::vector<OptionQuote>> optionQuotes;

    public:

        OptionAggregate(std::string ticker, std::unique_ptr<std::vector<OptionQuote>> optionQuotes); 

        ~OptionAggregate() = default;

        void print(int indent = 0);

};


#endif

