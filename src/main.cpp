#include <iostream>
#include <chrono>
#include <string>
#include <sstream>
#include <vector>

#include "order.h"
#include "book.h"
#include "server.h"

using namespace std;

vector < string > split(const string &text) {   // to split the text like buy 10050 100 in 3 seperate words
    vector < string > words;
    string word;
    stringstream ss(text);   // istringstream can only read whereas stringstream can read and write both
    while (ss >> word) words.push_back(word);
    return words;
}

void run_server() {
    OrderBook book; 

    TCPServer server(8080);
    u64 curr_order_id = 1;

    server.accept_connection();
    server.send_message("Hi! Welcome to the Exchange. Place order using this format: [BUY/SELL] [PRICE] [QUANTITY]\n");

    while (true) { // this will keep on taking message from client and place orders
        string raw = server.read_message();
        if (raw == "") {
            cout << "Client disconnected.\n";
            break;
        }

        vector < string > tokens = split(raw);
        if (tokens.size() >= 3) {
            string action = tokens[0];
            u64 price = stoull(tokens[1]); // stoull used to convert a string to unsigned long long integer if possible.
            u32 quantity = stoul(tokens[2]); // stoul same but for unsigned long(32 bit)

            // for not unsigned, just remove u, stoll 

            Order* new_order = new Order(); // because we are inside while loop, we cannot memory on stack, as it will be destroyed at loop end
            // new will just make a memory on heap to use it again and again, however it should always be deleted when its work is done
            new_order->price = price;
            new_order->quantity = quantity;
            new_order->next = nullptr;
            new_order->prev = nullptr;
            
            if (action == "BUY") new_order->side = Side::Buy;
            else if (action == "SELL") new_order->side = Side::Sell;
            else {
                server.send_message("Invalid command. Use BUY or SELL.\n");
                delete new_order;
                continue;
            }
            new_order->id = curr_order_id;
            curr_order_id++;

            cout <<  "\n[NET-IN] Received: " << action << " " << quantity << " shares at $" << price << "\n"; // NET-IN represents message from network just arrived

            book.process_order(new_order);
            book.print_book();
            server.send_message("Acknowledgment: Order " + to_string(new_order->id) + " succesfully processed!.\n");

        }
        else {
            server.send_message("ERROR: Invalid format. Example: BUY 10050 100\n");
        }
    }


    return;
}

void run_benchmark() {
    OrderBook engine;
    const int total_orders = 1000000; // 1 Million Orders

    
    vector<Order> memory_pool(total_orders); // allocating memory to every order and not doing any heap allocation on hot line

    cout << "Generating " << total_orders << " orders in memory...\n";
    for (int i = 0; i < total_orders; ++i) {
        memory_pool[i].id = i + 1;
        memory_pool[i].price = 10000 + (i % 50); // tight $50 spread
        memory_pool[i].quantity = 10;
        memory_pool[i].side = (i % 2 == 0) ? Side::Buy : Side::Sell; // alternate buys and sells
        memory_pool[i].next = nullptr;
        memory_pool[i].prev = nullptr;
    }

    cout << "Firing " << total_orders << " orders into the engine...\n";

    auto start_time = chrono::high_resolution_clock::now(); // cpu stopwatch

    // the hot line
    for (int i = 0; i < total_orders; ++i) {
        engine.process_order(&memory_pool[i]);
    }

    auto end_time = chrono::high_resolution_clock::now();

    
    auto duration_ms = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
    auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(end_time - start_time).count();

    double orders_per_second = (total_orders/(double)duration_ms) * 1000.0;
    double time_per_order = (double)duration_ns / total_orders;

    cout << "\n=======================================\n";
    cout << "       CORE ENGINE BENCHMARK RESULTS   \n";
    cout << "=======================================\n";
    cout << "Total Time Processed: " << duration_ms << " ms\n";
    cout << "Tick-to-Trade Latency: " << time_per_order << " nanoseconds/order\n";
    cout << "Max Throughput: " << orders_per_second << " orders/second\n";
    cout << "=======================================\n\n";

    return;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--benchmark") run_benchmark();
    else run_server();
    return 0;
}