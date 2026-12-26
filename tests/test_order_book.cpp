#include <catch2/catch_test_macros.hpp>

#include "lob/order_book.hpp"

using namespace lob;

// Milestone 2 tests: resting orders only. Bids stay below asks (no crossing).

TEST_CASE("empty book has no best prices", "[book]") {
    OrderBook book;
    REQUIRE_FALSE(book.best_bid().has_value());
    REQUIRE_FALSE(book.best_ask().has_value());
    REQUIRE(book.order_count() == 0);
}

TEST_CASE("best bid is the highest buy price", "[book]") {
    OrderBook book;
    REQUIRE(book.add_limit(1, Side::Buy, 100, 10));
    REQUIRE(book.add_limit(2, Side::Buy, 102, 5));
    REQUIRE(book.add_limit(3, Side::Buy, 101, 7));
    REQUIRE(book.best_bid() == 102);
    REQUIRE_FALSE(book.best_ask().has_value());
    REQUIRE(book.order_count() == 3);
}

TEST_CASE("best ask is the lowest sell price", "[book]") {
    OrderBook book;
    REQUIRE(book.add_limit(1, Side::Sell, 105, 10));
    REQUIRE(book.add_limit(2, Side::Sell, 103, 5));
    REQUIRE(book.add_limit(3, Side::Sell, 104, 7));
    REQUIRE(book.best_ask() == 103);
    REQUIRE_FALSE(book.best_bid().has_value());
}

TEST_CASE("volume aggregates orders at the same price level", "[book]") {
    OrderBook book;
    book.add_limit(1, Side::Buy, 100, 10);
    book.add_limit(2, Side::Buy, 100, 25);
    book.add_limit(3, Side::Buy, 99, 4);
    REQUIRE(book.volume_at(Side::Buy, 100) == 35);
    REQUIRE(book.volume_at(Side::Buy, 99) == 4);
    REQUIRE(book.volume_at(Side::Buy, 98) == 0);
    REQUIRE(book.volume_at(Side::Sell, 100) == 0);
}

TEST_CASE("duplicate id and zero quantity are rejected", "[book]") {
    OrderBook book;
    REQUIRE(book.add_limit(1, Side::Buy, 100, 10));
    REQUIRE_FALSE(book.add_limit(1, Side::Sell, 110, 10));  // id already live
    REQUIRE_FALSE(book.add_limit(2, Side::Buy, 100, 0));    // zero qty
    REQUIRE(book.order_count() == 1);
    REQUIRE(book.volume_at(Side::Buy, 100) == 10);
}

TEST_CASE("cancel removes the order and its volume", "[cancel]") {
    OrderBook book;
    book.add_limit(1, Side::Buy, 100, 10);
    book.add_limit(2, Side::Buy, 100, 25);
    REQUIRE(book.cancel(1));
    REQUIRE(book.volume_at(Side::Buy, 100) == 25);
    REQUIRE(book.order_count() == 1);
}

TEST_CASE("cancel of unknown or already-cancelled id fails", "[cancel]") {
    OrderBook book;
    book.add_limit(1, Side::Buy, 100, 10);
    REQUIRE_FALSE(book.cancel(99));
    REQUIRE(book.cancel(1));
    REQUIRE_FALSE(book.cancel(1));
}

TEST_CASE("cancelling the last order at a level moves the best price", "[cancel]") {
    OrderBook book;
    book.add_limit(1, Side::Buy, 102, 5);
    book.add_limit(2, Side::Buy, 100, 5);
    book.add_limit(3, Side::Sell, 110, 5);
    book.add_limit(4, Side::Sell, 112, 5);

    REQUIRE(book.cancel(1));
    REQUIRE(book.best_bid() == 100);

    REQUIRE(book.cancel(3));
    REQUIRE(book.best_ask() == 112);

    REQUIRE(book.cancel(2));
    REQUIRE(book.cancel(4));
    REQUIRE_FALSE(book.best_bid().has_value());
    REQUIRE_FALSE(book.best_ask().has_value());
    REQUIRE(book.order_count() == 0);
}

TEST_CASE("an id can be reused after its order is cancelled", "[cancel]") {
    OrderBook book;
    REQUIRE(book.add_limit(1, Side::Buy, 100, 10));
    REQUIRE(book.cancel(1));
    REQUIRE(book.add_limit(1, Side::Sell, 120, 3));
    REQUIRE(book.best_ask() == 120);
    REQUIRE_FALSE(book.best_bid().has_value());
}
