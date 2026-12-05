#include <iostream>
#include <string>
#include "Order.h"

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

void menuhandleSearch(const Inventory& inventory) {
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

void menuProcessPurchase(Inventory& inventory) {
    std::string customer;
    std::cout << "Customer name: ";
    std::getline(std::cin, customer);
    while (customer.empty()) {
        std::cout << "Name cannot be empty. Customer name: ";
        std::getline(std::cin, customer);
    }

    Order order(customer);

    // keep asking for items until the user types 0
    while (true) {
        std::string id;
        int quantity;
        Product product;

        std::cout << "Product ID (0 to finish): ";
        std::getline(std::cin, id);
        if (id == "0") {
            break;
        }

        if (!inventory.getProduct(id, product)) {
            std::cout << "No product with ID " << id << " found.\n";
            continue;
        }

        std::cout << "Quantity of " << product.getName() << ": ";
        std::cin >> quantity;
        std::cin.ignore();

        if (quantity <= 0) {
            std::cout << "Quantity must be at least 1.\n";
        } else if (!inventory.hasStock(id, quantity)) {
            std::cout << "Only " << product.getQuantity() << " of "
                      << product.getName() << " in stock.\n";
        } else if (order.addItem(product, quantity)) {
            std::cout << "Added " << quantity << " x " << product.getName() << ".\n";
        }
    }

    // the final, complete check happens here, and stock is reduced only if it passes
    std::string problem;
    if (order.completeSale(inventory, problem)) {
        std::cout << "\nSale completed.\n\n";
        order.displayItems();
    } else {
        std::cout << "\nSale not completed:\n" << problem;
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
            case 4: menuhandleSearch(inventory);    break;
            case 5: inventory.displayAll();         break;
            case 6: menuLowStock(inventory);        break;
            case 7: menuProcessPurchase(inventory); break;
            case 8: std::cout << "Coming soon (Question 3).\n"; break;
            case 9: std::cout << "Goodbye.\n";      break;
            default: std::cout << "Unknown option.\n";
        }
    } while (choice != 9);

    return 0;
}