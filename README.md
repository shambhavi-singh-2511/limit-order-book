# order-book

A limit order book and matching engine in C++20, built from scratch.

**Status:** work in progress. Resting orders and cancel first, then matching, then benchmarks.

## Build and test

Requires CMake 3.20+ and a C++20 compiler (MSVC 2019+, GCC 11+, or Clang 13+). Catch2 is fetched automatically.

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Layout

- `include/lob/`: public headers (types, `OrderBook`)
- `src/`: implementation
- `tests/`: Catch2 tests
- `DESIGN.md`: data-structure choices and trade-offs

## Benchmarks

Coming after matching is in place.

## License

MIT
