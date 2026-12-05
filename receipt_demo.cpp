// Question 3(e): demonstrates the discount and receipt for Kofi's purchase.
// Build:  g++ -std=c++17 -Wall -Wextra receipt_demo.cpp -o receipt_demo
#include <iostream>
#include <iomanip>
#include "Product.h"
#include "Order.h"
#include "Discount.h"
#include "Receipt.h"

int main()
{
    // Kofi's items (details match the sample data in the brief)
    Product rice("P001", "Rice (5kg)", 120.00, 15);
    Product oil("P002", "Cooking Oil (1L)", 45.00, 8);
    Product biscuit("P005", "Biscuit", 8.00, 30);
    Product softDrink("P006", "Soft Drink", 12.00, 4);

    Order kofi("Kofi");
    kofi.addItem(rice, 1);
    kofi.addItem(oil, 2);
    kofi.addItem(biscuit, 3);
    kofi.addItem(softDrink, 2);

    kofi.displayItems();

    double total = kofi.getTotal();
    std::cout << std::fixed << std::setprecision(2)
              << "\nSubtotal        : " << total
              << "\nDiscount rate   : " << Discount::getRate(total) * 100 << "%"
              << "\nDiscount amount : " << Discount::getAmount(total)
              << "\nFinal amount    : " << Discount::getFinalAmount(total) << '\n';

    Receipt receipt(kofi, 1001);
    receipt.display();

    return 0;
}
