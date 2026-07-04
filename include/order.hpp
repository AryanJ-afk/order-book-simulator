#pragma once // makes sure that it is imported only once and duplicate imports are ignored
#include <cstdint> //to get explicit sized integers

enum class Side { Buy, Sell };
enum class Type { Limit, Market };

struct Order {
    uint64_t id;        // unique — needed to cancel/modify
    Side     side;      // Buy or Sell
    Type     type;
    int64_t  price;     // in ticks (integer keeps matching exact)
    uint32_t quantity;  // remaining qty, shrinks as it fills
};