// ============================================================================
//  test_main.cpp: entry point of the program
//
//  The ShopSystem class (see shop_system.h) does all the work. main() only
//  creates the system and starts it, so the program is organised into classes
//  instead of being written inside main().
//
//  Build:  g++ -std=c++17 -Wall -Wextra test_main.cpp -o shop
//  Run:    ./shop
// ============================================================================
#include "shop_system.h"

int main()
{
    ShopSystem shop; // creates the inventory with the 8 sample products
    shop.run();      // shows the menu until the user chooses Exit
    return 0;
}
