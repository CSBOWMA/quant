#ifndef OPTION_UTILS_H
#define OPTION_UTILS_H

#include <chrono>
#include <string>

#include "option_type.h"

class OptionUtils {
    private:
        OptionUtils() = delete;

    public: 
    static std::chrono::milliseconds expirationFromTicker(std::string ticker);
    static float strikePriceFromTicker(std::string ticker);
    static OptionType optionTypeFromTicker(std::string ticker);
    static std::string millisToDateString(std::chrono::milliseconds ms);
};


#endif
