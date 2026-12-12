
#include "OrderBook.hpp"

#include <vector>
#include <iostream>
void printTrades(std::vector<Trade> trades) {
    std::cout << "trades: \n";
    for (Trade& trade: trades) {
        std::cout << "  (" << trade.price << ", x" << trade.quantity << ")\n";
    }
    std::cout << '\n';
}

int main(void) {
    OrderBook ob;
    ob.submit({7, Side::Buy, 100, 3});
    ob.submit({5, Side::Buy, 110, 2});
    ob.submit({6, Side::Buy, 100, 4});
    ob.printAll();
    ob.submit({13, Side::Sell, 130, 5});
    printTrades(
        ob.modify(13, 110, 4) );
    ob.printAll();
    ob.submit({10, Side::Buy, 90, 3});
    ob.submit({11, Side::Sell, 120, 5});
    ob.submit({1, Side::Sell, 90, 5});
    printTrades(
        ob.submit({2, Side::Buy, 100, 3})
    );
    ob.printAll();
    return 0;
}
