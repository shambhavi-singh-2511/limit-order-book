#pragma once

#include <cstdint>

namespace lob {

using OrderId  = std::uint64_t;
using Price    = std::int64_t;   // integer ticks, never floating point
using Quantity = std::uint32_t;

enum class Side : std::uint8_t { Buy, Sell };

struct Order {
    OrderId  id;
    Side     side;
    Price    price;
    Quantity qty;
};

// Produced by matching (milestone 3).
struct Trade {
    OrderId  taker_id;
    OrderId  maker_id;
    Price    price;      // always the resting (maker) order's price
    Quantity qty;
};

}  // namespace lob
