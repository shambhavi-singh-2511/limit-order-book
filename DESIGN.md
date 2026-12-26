# Design notes

Fill this in as you build. Interviewers will ask about exactly these points.

## Data structures
- Price levels per side: _what container, why, cost of best-price lookup / insert / erase_
- Orders within a level: _what container, why FIFO is preserved_
- Order id lookup: _what container, how cancel reaches the order in O(1)_

## Invariants
- _e.g. no empty price level is ever kept; every live id appears exactly once_

## Matching rules (milestone 3)
- Price-time priority
- Trades execute at the resting order's price
- Partial fills, market orders

## Known limitations / what I would change at scale
- _e.g. node-based containers hurt cache locality; flat array of levels over a bounded price range; pooled allocation_

## Benchmarks (milestone 5)
- Hardware, compiler, flags, workload, results. Only numbers you measured.
