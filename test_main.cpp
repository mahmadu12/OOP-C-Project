// ============================================================================
//  test_main.cpp  -  entry point of the program
//
//  All the work is done by the ShopApp class (see ShopApp.h). main() only
//  creates the application and starts it, so the system is organised into
//  classes instead of being written inside main().
//
//  Build:  g++ -std=c++17 -Wall -Wextra test_main.cpp -o shop
//  Run:    ./shop
// ============================================================================
#include "ShopApp.h"

int main()
{
    ShopApp app; // creates the inventory with the 8 sample products
    app.run();   // shows the menu until the user chooses Exit
    return 0;
}
