#include <iostream>
#include "order.h"
#include "book.h"

int main() {
    OrderBook book; 

    // temp orders to check
    Order sell1{1, 10050, 100, Side::Sell, nullptr, nullptr};
    Order sell2{2, 10050, 50,  Side::Sell, nullptr, nullptr};
    Order sell3{3, 10060, 200, Side::Sell, nullptr, nullptr};

    std::cout << "--- Market Open ---\n";
    book.process_order(&sell1);
    book.process_order(&sell2);
    book.process_order(&sell3);

    book.print_book();


    std::cout << "\n--- Aggressive Buy Order Arrives ---\n\n";
    // an aggressive buy order for 151 shares at 10050 when executed against sell1 will have 100 share trade and against sell2 will have 50 share trade

    // rest 1 buy order will rest in the orderbook
    Order aggressive_buy{4, 10050, 151, Side::Buy, nullptr, nullptr};
    book.process_order(&aggressive_buy);

    book.print_book();

    return 0;
}