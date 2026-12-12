#include <iostream>
#include <iomanip>
#include "Product.h"
int main()
{
    std::cout << std::boolalpha << std::fixed << std::setprecision(2);
    Product rice("P001", "Rice (5kg)", 120.00, 15);
    std::cout << "ID: " << rice.getID() << ", name: " << rice.getName()
              << ", price: " << rice.getPrice() << ", quantity: " << rice.getQuantity() << "\n";
    rice.displayItem();
    std::cout << "\n--- the setters check before they store ---\n";
    std::cout << "setPrice(-5)      returns " << rice.setPrice(-5)
              << ", price is still " << rice.getPrice() << "\n";
    std::cout << "setPrice(130)     returns " << rice.setPrice(130)
              << ", price is now " << rice.getPrice() << "\n";
    std::cout << "setQuantity(-1)   returns " << rice.setQuantity(-1)
              << ", quantity is still " << rice.getQuantity() << "\n";
    std::cout << "setName(\"\")     returns " << rice.setName("")
              << ", name is still " << rice.getName() << "\n";
    std::cout << "\n--- the constructor uses the same checks ---\n";
    Product bad("P002",
                "", -3.0, -9);
    bad.displayItem();
    std::cout << "\n--- the other two constructors ---\n";
    Product empty;
    empty.displayItem();
    Product milk("P004", "Milk (Tin)");
    milk.displayItem();
}