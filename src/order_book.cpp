#include "lob/order_book.hpp"
#include <iterator>
namespace lob {
std::optional<Price> OrderBook::best_bid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::best_ask() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;
}

std::size_t OrderBook::order_count() const {
    return index_.size();
}

bool OrderBook::add_limit(OrderId id, Side side, Price price, Quantity qty) {
    if (qty == 0 || index_.count(id) != 0) return false;

    PriceLevel* level = (side == Side::Buy) ? &bids_[price] : &asks_[price];

    level->orders.push_back(Order{id, side, price, qty});
    level->total_qty += qty;
    index_.emplace(id, Locator{side, price, std::prev(level->orders.end())});
    return true;
}

Quantity OrderBook::volume_at(Side side, Price price) const {
    if (side == Side::Buy) {
        auto it = bids_.find(price);
        return it == bids_.end() ? 0 : it->second.total_qty;
    }
    auto it = asks_.find(price);
    return it == asks_.end() ? 0 : it->second.total_qty;
}

bool OrderBook::cancel(OrderId) {
    return false;  // TODO(you)
}

}  // namespace lob
