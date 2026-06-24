#pragma once    // only purpose is being header guard, it prevents header from being used more than once, and hence preventing multiple definition error
                // in older versions, #ifndef , #define, #endif is used, which checks if not defined, then define and then end if

#include <cstdint>  // int or long long etc. are platform dependent and not always 32 bit or 64 bit, however it gives us int_32 etc. which fixes bit of data type

using i32 = int32_t;
using i64 = int64_t;
using u32 = uint32_t;    // unsigned
using u64 = uint64_t;   // unsigned


// scoped enumeration, by making it scoped, names dont leak out, so i can easily use buy as variable name
// for proper use, i have to use Side::Buy 
enum class Side {
    Buy,
    Sell,
};

// bundle related data together in one single block
struct Order{
    u64 id;
    u64 price;
    u32 quantity; // at one time, number of orders coming wont have quantity exceeding some billions
    Side side;
    Order* next = nullptr;
    Order* prev = nullptr;
};


// imagine three orders coming in line, Alice, Bob and Charlie
// Alice.prev = nullptr
// Alice.next = memory of bob
// Bob.prev = memory of Alice
// Bob.next = memory of Charlie
// Charlie.prev = memory of Bob
// Charlie.nexxt = nullptr

// to easily remove Bob now, just set Alice.next as memory of charlie, and charlie.prev as memory of alice
// bob removed easily in O(1)



