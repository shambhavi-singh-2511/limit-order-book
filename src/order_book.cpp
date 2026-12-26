#include "lob/order_book.hpp"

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

bool OrderBook::add_limit(OrderId, Side, Price, Quantity) {
    return false;  // TODO(you)
}

bool OrderBook::cancel(OrderId) {
    return false;  // TODO(you)
}

std::optional<Price> OrderBook::best_bid() const {
    return std::nullopt;  // TODO(you)
}

std::optional<Price> OrderBook::best_ask() const {
    return std::nullopt;  // TODO(you)
}

Quantity OrderBook::volume_at(Side, Price) const {
    return 0;  // TODO(you)
}

std::size_t OrderBook::order_count() const {
    return 0;  // TODO(you)
}

}  // namespace lob
