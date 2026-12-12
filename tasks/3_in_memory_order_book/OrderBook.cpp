// OrderBook.cpp

#include "OrderBook.hpp"

#include <iostream>
void OrderBook::printAll(void) {
    std::cout << "version: " << version_ << '\n';
    std::cout << "bestBid: " << bestBid().value_or(-1) << '\n';
    std::cout << "bestAsk: " << bestAsk().value_or(-1) << '\n';
    std::cout << " Bid\n";
    for (auto& [key, order] : bid_) {
        std::cout << "(" << order.price << ", x" << order.quantity << ")\n";
    }
    std::cout << " Ask\n";
    for (auto& [key, order] : ask_) {
        std::cout << "(" << order.price << ", x" << order.quantity << ")\n";
    }
    std::cout << '\n';
    return;
}

std::vector<Trade> OrderBook::transact(const Side& side) {
    std::vector<Trade> trades;
    for (;;) {
        if (bid_.empty() || ask_.empty()) { break; }
        Order& bestBid = bid_.begin()->second;
        Order& bestAsk = ask_.begin()->second;
        if (bestBid.price < bestAsk.price) { break; }
        Quantity qty = std::min(bestBid.quantity, bestAsk.quantity);
        Price price = (side == Side::Buy) ? bestAsk.price : bestBid.price;
        Trade trade = {
            bestBid.id, bestAsk.id, price, qty
        };
        trades.push_back(trade);
        if (bestBid.quantity == qty) { 
            index_.erase(bestBid.id); bid_.erase(bid_.begin()); }
        else { bid_.begin()->second.quantity -= qty; }
        if (bestAsk.quantity == qty) {
            index_.erase(bestAsk.id); ask_.erase(ask_.begin()); }
        else { ask_.begin()->second.quantity -= qty; }
    }
    return trades;
}

bool OrderBook::cancel(OrderId id) {
    auto it = index_.find(id);
    if (it == index_.end()){ return false; }
    std::pair<Side, Iter>& p = it->second;
    if (p.first == Side::Buy) { bid_.erase(p.second); }
    else { ask_.erase(p.second); }
    index_.erase(it);
    return true;
}

std::vector<Trade> OrderBook::submit(const Order& order) {
    Key key = { order.price, version_ + 1 };
    Iter it; bool b;

    if (order.side == Side::Buy) { std::tie(it, b) = bid_.emplace(key, order); }
    else if (order.side == Side::Sell) { std::tie(it, b) = ask_.emplace(key, order); }
    else { throw std::invalid_argument("Invalie order side"); }
    index_.emplace(order.id, make_pair(order.side, it));
    version_++;

    return transact(order.side);
}

std::vector<Trade> OrderBook::modify(OrderId id, Price newPrice, Quantity newQuantity) {
    auto it = index_.find(id);
    if (it == index_.end()) { throw std::out_of_range(""); }
    if (newQuantity == 0) { cancel(id); return {}; }
    Iter& oit = it->second.second;
    Order order = oit->second;
    if (order.price == newPrice && newQuantity <= order.quantity) {
        oit->second.quantity = newQuantity; return {};
    }
    cancel(id);
    return submit({id, order.side, newPrice, newQuantity});
}

std::optional<Price> OrderBook::bestBid() const {
    if (bid_.empty()) { return std::nullopt; }
    return bid_.begin()->first.first;
}
std::optional<Price> OrderBook::bestAsk() const {
    if (ask_.empty()) { return std::nullopt; }
    return ask_.begin()->first.first;
}
