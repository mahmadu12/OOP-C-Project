#include <iostream>
#include <string>
#include "Inventory.h"

// display the menu options
void showMenu() {
    std::cout << "\n1. Add New Product\n"
                 "2. Update Product Price\n"
                 "3. Update Product Quantity\n"
                 "4. Search for Product\n"
                 "5. Display All Products\n"
                 "6. Display Low-Stock Products\n"
                 "7. Process Customer Purchase\n"
                 "8. Display Sales Receipt\n"
                 "9. Exit\nChoice: ";
}

// the menu option functions
void menuAddProduct(Inventory& inventory) {
    std::string name;
    double price;
    int quantity;

    std::string newID = inventory.generateNextID();
    std::cout << "New product ID: " << newID << '\n';

    std::cout << "Enter product name: ";
    std::getline(std::cin, name);
    std::cout << "Enter product price: ";
    std::cin >> price;
    std::cin.ignore();
    std::cout << "Enter product quantity: ";
    std::cin >> quantity;
    std::cin.ignore();

    if (inventory.addProduct(name, price, quantity)) {
        std::cout << "Product added with ID " << newID << ".\n";
    } else {
        std::cout << "Could not add: name empty, or price/quantity negative.\n";
    }
}

void menuUpdatePrice(Inventory& inventory) {
    std::string id;
    double price;

    std::cout << "Enter product ID: ";
    std::getline(std::cin, id);
    if (!inventory.idExists(id)) {
        std::cout << "No product with ID " << id << " found.\n";
        return;
    }

    std::cout << "Enter new price: ";
    std::cin >> price;
    std::cin.ignore();

    if (inventory.updatePrice(id, price)) {
        std::cout << "Price updated.\n";
    } else {
        std::cout << "Invalid price: it cannot be negative.\n";
    }
}

void menuUpdateQuantity(Inventory& inventory) {
    std::string id;
    int quantity;

    std::cout << "Enter product ID: ";
    std::getline(std::cin, id);
    if (!inventory.idExists(id)) {
        std::cout << "No product with ID " << id << " found.\n";
        return;
    }

    std::cout << "Enter new quantity: ";
    std::cin >> quantity;
    std::cin.ignore();

    if (inventory.updateQuantity(id, quantity)) {
        std::cout << "Quantity updated.\n";
    } else {
        std::cout << "Invalid quantity: it cannot be negative.\n";
    }
}

void menuSearch(const Inventory& inventory) {
    std::string id;
    std::cout << "Enter product ID: ";
    std::getline(std::cin, id);

    if (!inventory.searchByID(id)) {
        std::cout << "No product with ID " << id << " found.\n";
    }
}

void menuLowStock(const Inventory& inventory) {
    if (!inventory.displayLowStock()) {
        std::cout << "No low-stock products.\n";
    }
}


int main() {
    Inventory inventory;

    int choice;
    do {
        showMenu();
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: menuAddProduct(inventory);      break;
            case 2: menuUpdatePrice(inventory);     break;
            case 3: menuUpdateQuantity(inventory);  break;
            case 4: menuSearch(inventory);          break;
            case 5: inventory.displayAll();           break;
            case 6: menuLowStock(inventory);        break;
            case 7:
            case 8: std::cout << "Coming soon (Questions 2 and 3).\n"; break;
            case 9: std::cout << "Goodbye.\n";        break;
            default: std::cout << "Unknown option.\n";
        }
    } while (choice != 9);

    return 0;
}