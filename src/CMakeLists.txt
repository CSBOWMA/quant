#Collect all source files
set(SOURCES
    market_quote.cpp
    option_quote.cpp
    stock_quote.cpp
    market_data.cpp
    option_data.cpp
    stock_data.cpp
    option_utils.cpp
    stock_aggregate.cpp
    option_aggregate.cpp
)

add_library(quant_engine ${SOURCES})

#Link headers to library
target_include_directories(quant_engine PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)
