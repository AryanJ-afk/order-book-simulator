#pragma once
#include <cstdint>
#include <map>
#include <deque>
#include <vector>
#include <algorithm>
#include <functional>
#include "order.hpp"
#include "trade.hpp"

class Book {
public:
    // incoming LIMIT order: match against the book, rest any leftover
    std::vector<Trade> submit(Order in) {
        std::vector<Trade> trades;
        if (in.side == Side::Buy) matchAgainst(in, asks_, trades); // buy crosses asks
        else                      matchAgainst(in, bids_, trades); // sell crosses bids
        if (in.type == Type::Limit && in.quantity > 0) add(in);    // leftover rests
        return trades;
    }

    bool cancel(uint64_t id) {
        return cancelFrom(bids_, id) || cancelFrom(asks_, id);
    }
   

private:
    void add(const Order& o) {
        if (o.side == Side::Buy) bids_[o.price].push_back(o);
        else                     asks_[o.price].push_back(o);
    }

    template <typename BookSide>
    void matchAgainst(Order& in, BookSide& opp, std::vector<Trade>& trades) {
        while (in.quantity > 0 && !opp.empty()) {
            auto best = opp.begin();               // best price on opposite side
            int64_t px = best->first;

            bool crosses = (in.type == Type::Market) ? true
                 : (in.side == Side::Buy)    ? in.price >= px
                                             : in.price <= px;
            if (!crosses) break;                   // no price overlap → stop

            Order& resting = best->second.front(); // oldest at this price
            uint32_t fill = std::min(in.quantity, resting.quantity);

            trades.push_back({in.id, resting.id, px, fill});
            in.quantity      -= fill;
            resting.quantity -= fill;

            if (resting.quantity == 0) best->second.pop_front(); // filled → remove order
            if (best->second.empty())  opp.erase(best);          // empty → remove level
        }
    }

    template <typename BookSide>
    bool cancelFrom(BookSide& side, uint64_t id) {
        for (auto lvl = side.begin(); lvl != side.end(); ++lvl) {
            auto& q = lvl->second;
            for (auto it = q.begin(); it != q.end(); ++it)
                if (it->id == id) {
                    q.erase(it);
                    if (q.empty()) side.erase(lvl);
                    return true;
                }
        }
        return false;
    }
    /*
    std::map<key, value, compare>
    key - what you look up by
    value - what's stored (double ended queue in this case)
    compare - how keys are sorted (std::greater = greatest first). Default is std::less.

    bids looks like 10.20 → [ {id:1, qty:5}, {id:3, qty:8} ]
    */
    std::map<int64_t, std::deque<Order>, std::greater<int64_t>> bids_;
    std::map<int64_t, std::deque<Order>>                        asks_;
};