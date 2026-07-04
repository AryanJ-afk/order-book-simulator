# Order Book Matching Engine (C++)

A limit order book with price-time priority matching. Reads an order stream from a CSV and replays it through the book, printing trades.

## Features
- Limit and market orders
- Price-time priority (best price first, then oldest first)
- Partial fills
- Order cancellation
- CSV order-stream replay

## Structure
```
orderbook/
├── include/
│   ├── order.hpp     # Order + Side/Type enums
│   ├── trade.hpp     # Trade record
│   └── book.hpp      # Book + matching logic
├── src/
│   └── main.cpp      # CSV driver
├── orders.csv        # input order stream
└── CMakeLists.txt
```

## Build & Run
```
g++ -std=c++17 -Iinclude src/main.cpp -o orderbook
./orderbook
```
Run from the project root so it finds `orders.csv`.

## Order Format
`id,side,type,price,qty`
- **side**: `B` (buy) or `S` (sell)
- **type**: `L` (limit), `M` (market), `C` (cancel — only `id` matters)

Example:
```
1,S,L,1030,50
2,S,L,1025,40
3,B,L,1030,60
```