# Design notes

## Scope
A limit order book in C++20. Currently supports resting limit orders, cancel by id, and best bid/ask and per-level volume queries. Matching and benchmarks are planned and not yet implemented.

## Data structures

**Price levels (per side).** Each side is a `std::map` keyed by price. Bids use `std::greater<Price>` so `begin()` is always the highest bid. Asks use the default ordering so `begin()` is the lowest ask. Reading the best price is O(1). Inserting a new level or erasing one is O(log n) in the number of distinct price levels.

**Orders within a level.** Each level holds a `std::list<Order>` plus a running `total_qty`. New orders are appended at the back, so the front is the oldest order. This gives first-in-first-out (time priority) at a price, which matching will need. A list is used because erasing a node does not invalidate iterators to other nodes.

**Cancel by id.** A `std::unordered_map<OrderId, Locator>` maps each live order id to its side, price and list iterator. Cancel looks the id up, jumps straight to the order in its list and erases it, so it does not scan the book. Average cost is O(1) for the id lookup and list erase, plus O(log n) to find the price level.

## Invariants
- Every live order id appears in the id map exactly once.
- Every id in the map points to an order that exists in a non-empty price level.
- Empty price levels are erased immediately, so `best_bid()` and `best_ask()` are always correct.
- `total_qty` of a level equals the sum of the quantities in its list.
- Prices are integer ticks, never floating point, to avoid rounding errors.

## Behaviour
- `add_limit` rejects zero quantity and ids that are already live.
- `cancel` returns false for unknown or already-cancelled ids.
- Ids can be reused after the order is cancelled.
- Orders currently only rest in the book. Crossing orders are not matched yet.

## Known limitations and what I would change at scale
- `std::map` and `std::list` are node-based, so every order and level is a separate allocation and the data is scattered in memory. This hurts cache locality and adds allocator cost.
- A faster design would store price levels in a flat array indexed by price over a bounded range, and keep orders in a pooled or arena allocator with intrusive links.
- `unordered_map` hashing is another source of latency. A preallocated array indexed by order id is an option if ids are dense.
- The book is single-threaded. A real system would also need to consider sequencing and thread safety.

## Planned next
- Price-time priority matching (limit and market orders, partial fills, trades at the resting price).
- A benchmark harness with a seeded order flow, reporting p50, p99 and p99.9 latency and throughput, with hardware and compiler noted.