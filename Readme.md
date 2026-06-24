Day1 Progress:

1. Started building my matching_engine project (initialized some folders in directory).
2. First wrote CMakeLists.txt (documentation helped to understand some commands).
3. Wrote order.h first to easily access the feature of orders like prices,id etc.
4. Did a test run on main.cpp by checking the features.
5. Wrote book.h to check the .next and .prev feature, appending new orders to process .next and .prev.
6. Did a test run on main.cpp by initializing some random orders and appending them to each other.


Day2 Progress:

1. Added remove_order function and introduced a new general process_order function, which essentially takes new orders, matches them against current resting orders, and does suitable trades.
2. Did a test run on main.cpp by sending new trades and matching them.
3. Added few other things in book.h, which stores the left out orders back to the orderbook.
4. Also added a visual printbook to see the current situation of orderbook.
5. Did a test run by taking extra orders and checking the orderbook before and after trade in main.cpp.