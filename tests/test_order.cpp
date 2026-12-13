#include <iostream>
#include "Order.h"
int main() {
Product rice("P001", "Rice (5kg)", 120.00, 15);
Product oil("P002", "Cooking Oil (1L)", 45.00, 8);
Product biscuit("P005", "Biscuit", 8.00, 30);
Product drink("P006", "Soft Drink", 12.00, 4);
Order order("Kofi");
order.addItem(rice, 1);
order.addItem(oil, 2);
order.addItem(biscuit, 3);
order.addItem(drink, 2);
order.displayOrder();
std::cout << "\n--- adding rice again (qty 1) ---\n";
std::cout << "returned: " << std::boolalpha << order.addItem(rice, 1) << '\n';
order.displayOrder();
std::cout << "\n--- bad quantities ---\n";
std::cout << "qty 0 returns: " << order.addItem(biscuit, 0) << '\n';
std::cout << "qty -2 returns: " << order.addItem(biscuit, -2) << '\n';
std::cout << "total unchanged: " << order.getTotal() << '\n';
}