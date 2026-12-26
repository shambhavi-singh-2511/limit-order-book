#pragma once

#include <cstddef>
#include <optional>
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
#include "lob/types.hpp"
 
namespace lob {

// Limit order book.
//
// Milestone 2 (current): orders only REST in the book. No matching yet, so
// callers must not submit crossing orders (bid >= best ask / ask <= best bid).
// Milestone 3 adds price-time-priority matching on top of this structure.
class OrderBook {
public:
    // Rest a limit order. Returns false (and changes nothing) if the id is
    // already live in the book or qty == 0.
    bool add_limit(OrderId id, Side side, Price price, Quantity qty);

    // Remove a resting order. Returns false if the id is not live.
    bool cancel(OrderId id);

    std::optional<Price> best_bid() const;   // highest resting buy price
    std::optional<Price> best_ask() const;   // lowest resting sell price

    // Total resting quantity at one price level (0 if the level is empty).
    Quantity volume_at(Side side, Price price) const;

    // Number of live resting orders.
    std::size_t order_count() const;

private:
    struct PriceLevel {
    std::list<Order> orders;      // front = oldest (FIFO)
    Quantity total_qty = 0;
};
struct Locator {
    Side side;
    Price price;
    std::list<Order>::iterator it;
};

std::map<Price, PriceLevel, std::greater<Price>> bids_;  // begin() = best bid
std::map<Price, PriceLevel> asks_;                       // begin() = best ask
std::unordered_map<OrderId, Locator> index_;             // id -> location
// DESIGN.md. Requirements to satisfy:
    //   - best bid / best ask lookup fast
    //   - FIFO order within a price level (needed for price-time priority)
    //   - cancel by id in O(1) (or explain why not)
    //   - empty price levels must disappear so best_bid/best_ask stay correct
};

}  // namespace lob
