// OrderBook.hpp

#ifndef __ORDER_BOOK_HPP__
#define __ORDER_BOOK_HPP__

#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <vector>

using OrderId = uint64_t;
using Price = int64_t;
using Quantity = int64_t;

enum class Side {
    Buy,
    Sell
};

struct Order {
    OrderId id;
    Side side;
    Price price;
    Quantity quantity;
};

struct Trade {
    OrderId buyId;
    OrderId sellId;
    Price price;
    Quantity quantity;
};

class OrderBook {
private:
    using Version = uint64_t;
    using Key = std::pair<Price, Version>;

    Version version_ = 0;

    class CompareOrder_{
    public:
        Side side;
        bool operator()(const Key& a, const Key& b) const {
            if (a.first == b.first) { return a.second < b.second; }
            return (side == Side::Buy) ? a.first > b.first : a.first < b.first;
        }
    };

    using Map = std::map<Key, Order, CompareOrder_>;

    Map bid_{CompareOrder_{Side::Buy}};
    Map ask_{CompareOrder_{Side::Sell}};

    using Iter = typename Map::iterator;
    std::unordered_map<OrderId, std::pair<Side, Iter>> index_;

    std::vector<Trade> transact(const Side& side);

public:
    void printAll(void);

    bool cancel(OrderId id);

    std::vector<Trade> submit(const Order& order);

    std::vector<Trade> modify(OrderId id, Price newPrice, Quantity newQuantity);

    std::optional<Price> bestBid() const;
    std::optional<Price> bestAsk() const;
};

#endif
