#pragma once
#include <map>
#include <iostream>
#include "order.h"
#include <algorithm>

//using namespace std; // apparently we should never use namespace std in header, they are copied multiple times and cause namespace pollution

// it does the job of appending the new coming order iterators well and joining them to ->next and ->prev to form chain
struct PriceLevel {
    Order* head = nullptr;
    Order* tail = nullptr;


    void append_order(Order* new_order) {
        if (head == nullptr){
            head = new_order;
            tail = new_order;
        }
        else {
            tail->next = new_order;
            new_order->prev = tail;
            tail = new_order;
        }
    }

    void remove_order(Order* order) {
        if (order->prev) order->prev->next = order->next;
        if (order->next) order->next->prev = order->prev;
        if (head == order) head = order->next;
        if (tail ==order) tail = order->prev;
    
        order->next = nullptr;
        order->prev = nullptr;
    }
};

// private means that whatever defined in it can be used by functions defined in class only, 
// to use those things outside class, we have to put for example those functions in public,
// by default class is private
class OrderBook{
private: 
    std::map<u64,PriceLevel,std::greater<u64>>bids; // bids.begin() will always give us the highest amount one will pay for this stock
    std::map<u64,PriceLevel>asks; // asks.begin() will always give us the lowest amount in which one is ready to sell the stock
public:

    void print_book() {
        std::cout << "\n================================\n";
        std::cout << "       ORDER BOOK LADDER        \n";      // printing whatever exchanges we did
        std::cout << "================================\n";

        std::cout << "--- ASKS (Sellers) ---\n";


        if (asks.empty()) {
            std::cout << "  (Empty)\n";
        } 
        else {
            // asks is sorted lowest-to-highest and we want to print highest-to-lowest.
            for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
                u32 total_quantity = 0; 
                Order* current = it->second.head;
                
                while (current != nullptr) {
                    total_quantity += current->quantity; // printing sum of all orders at particular price
                    current = current->next;
                }
                std::cout << "$" << it->first << " | " << total_quantity << " shares\n";
            }
        }

        std::cout << "--------------------------------\n";

        // finding spread now
        if (!bids.empty() && !asks.empty()) {
            u64 spread = asks.begin()->first - bids.begin()->first;
            std::cout << "      SPREAD: $" << spread << "\n";
        } 
        else {
            std::cout << "      SPREAD: 0\n";
        }

        std::cout << "--------------------------------\n";


        std::cout << "--- BIDS (Buyers) ---\n";
        if (bids.empty()) {
            std::cout << "  (Empty)\n";
        } 
        else {
            for (auto it = bids.begin(); it != bids.end(); ++it) {
                u32 total_quantity = 0;
                Order* current = it->second.head;
                while (current != nullptr) {
                    total_quantity += current->quantity;
                    current = current->next;
                }
                std::cout << "$" << it->first << " | " << total_quantity << " shares\n";
            }
        }
        std::cout << "================================\n\n";
    }

    void process_order(Order* incoming) {
        if (incoming->side == Side::Buy) {
            auto it = asks.begin();
            while (it != asks.end() && incoming->quantity > 0 && incoming->price >= it->first) {
                // this ensures that stock is sold when we bought at a lower price that it
                PriceLevel& level = it->second; // & used so that we could directly change it->second or it would just make a clone
                Order* resting = level.head;
                while (resting != nullptr && incoming->quantity > 0) {
                    u32 trade_quantity = std::min(incoming->quantity,resting->quantity);
                    std::cout << "TRADE EXECUTED: " << trade_quantity << " shares at $" << resting->price << " (Orders: " << incoming->id << " & " << resting->id << ")\n";
                    incoming->quantity -= trade_quantity;
                    resting->quantity -= trade_quantity;
                    Order* next_order = resting->next;
                    if (resting->quantity == 0) {
                        level.remove_order(resting); //remove the order from this price level, if all finished
                    }
                    resting = next_order;
                }
                if (level.head == nullptr){
                    it = asks.erase(it); // if whole price level finished, start checking next price
                }
                else it++;
            }
            if (incoming->quantity > 0) { // all the prices checked, and no more trade can happen, store it in sell book 
                bids[incoming->price].append_order(incoming);
                std::cout << "Resting BUY order " << incoming->id << " for " << incoming->quantity << " shares at $" << incoming->price << "\n";
            }
        }
        else {
            auto it  = bids.begin();
            while (it != bids.end() && incoming->quantity > 0 && incoming->price <= it->first ) {
                PriceLevel& level = it->second;
                Order* resting = level.head;
                while (resting != nullptr && incoming->quantity > 0) {
                    u32 trade_quantity = std::min(incoming->quantity,resting->quantity);
                    std::cout << "TRADE EXECUTED: " << trade_quantity << " shares at $" << resting->price << " (Orders: " << resting->id << " & " << incoming->id << ")\n";
                    incoming->quantity -= trade_quantity;
                    resting->quantity -= trade_quantity;
                    Order* next_order = resting->next;
                    if (resting->quantity == 0) {
                        level.remove_order(resting);
                    }
                    resting = next_order;
                }
                if (level.head == nullptr) {
                    it = bids.erase(it);
                }
                else it++;
            }
            if (incoming->quantity > 0) {
                asks[incoming->price].append_order(incoming);
                std::cout << "Resting SELL order " << incoming->id << " for "<< incoming->quantity << " shares at $" << incoming->price << "\n";
            }
        }
    }

    // void add_order(Order* order) {
    //     if (order->side == Side::Buy) {
    //         bids[order->price].append_order(order);
    //         std::cout << "Buy order id : " << order->id << " added at price: " << order->price << "\n";
    //     }
    //     else {
    //         asks[order->price].append_order(order);
    //         std::cout << "Sell order id : " << order->id << " added at price: " << order->price << "\n";
    //     }
    // }
};

