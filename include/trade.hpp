#pragma once
#include <cstdint>

struct Trade {
    uint64_t taker_id;  // the incoming order
    uint64_t maker_id;  // the resting order it hit
    int64_t  price;     // executes at the resting order's price
    uint32_t quantity;
};