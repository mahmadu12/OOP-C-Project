#pragma once

// ============================================================================
//  shop_system.h: Question 4, System Integration and Demonstration
//
//  The menu, the input checks and the product, price and quantity handling
//  were written by Eli. When the team's files were combined into one system,
//  these changes were made (each is marked "added" or "changed" below):
//    - the menu numbers and labels now follow the project brief
//    - option 7 builds the order and completes the sale in one step
//    - the Discount and Receipt classes are used after every sale
//    - option 8 lists the saved receipts and shows one of them
//    - the stock check also happens when each item is entered
//    - input that ends (for example Ctrl+D) no longer repeats forever
//    - numbers and names are read as a whole line and checked completely, so
//      entries such as "5abc", "2.5" for a quantity or a name of only spaces are rejected
// ============================================================================

// Standard library headers for string handling, character checks, math validation, I/O, stream limits, and smart pointers
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>   // added: aligned columns in the receipt list
#include <iostream>
#include <memory>
#include <string>
#include <vector>    // added: the list of saved receipts
#include <exception> // added: catching the errors thrown by std::stoi and std::stod

// Project domain headers for inventory management, customer orders and receipts
#include "Inventory.h"
#include "Order.h"
#include "Receipt.h" // added: receipt and discount for every completed sale

// Creating a class to coordinate the menu, user input validation, and inventory workflows
class ShopSystem {
public:
    // Starts the main menu loop until the user chooses option 9 to exit
    void run() {
        while (!inputClosed_) {
            renderMenu();
            const int choice = promptInt("Select an option: ");

            // added: stop quietly if the keyboard input has ended
            if (inputClosed_) {
                return;
            }

            if (choice == 9) {
                std::cout << "Exiting Ama's Mini Mart system.\n";
                return;
            }

            dispatch(choice);
        }
    }

private:
    // Shop inventory instance
    Inventory inventory_;
    // added: every completed sale is kept as a receipt, with the next transaction number
    std::vector<Receipt> receipts_;
    int nextTransactionNo_{1001};
    // added: becomes true when the keyboard input ends, so no prompt repeats forever
    bool inputClosed_{false};

    // Removes leading and trailing whitespace characters from a string
    static std::string trim(const std::string& str) {
        size_t start = 0;
        while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start])) != 0) {
            ++start;
        }
        size_t end = str.size();
        while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1])) != 0) {
            --end;
        }
        return str.substr(start, end - start);
    }

    // Trims whitespace and converts a product ID to uppercase for consistent lookup
    static std::string normalizeId(const std::string& raw) {
        std::string normalized = trim(raw);
        for (size_t i = 0; i < normalized.size(); ++i) {
            normalized[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(normalized[i])));
        }
        return normalized;
    }

    // added: reads one whole line from the keyboard; returns false when the input has ended
    bool readLine(std::string& line) {
        if (!std::getline(std::cin, line)) {
            inputClosed_ = true;
            return false;
        }
        return true;
    }

    // Prompts repeatedly until a valid integer is entered
    // changed: the whole line must be a number, so "5abc" and "2.5" are rejected
    int promptInt(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!readLine(line)) {
                return 0; // the input ended, so stop asking
            }
            line = trim(line);
            try {
                size_t used = 0;
                const int value = std::stoi(line, &used);
                if (used == line.size()) {
                    return value;
                }
            } catch (const std::exception&) {
                // not a number, or too large for an int: fall through to the error message
            }
            std::cout << "Error: Expected a valid integer.\n";
        }
    }

    // Prompts repeatedly until a finite, non-negative number is entered
    // changed: the whole line must be a number (same idea as promptInt)
    double promptDouble(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!readLine(line)) {
                return 0.0; // the input ended, so stop asking
            }
            line = trim(line);
            try {
                size_t used = 0;
                const double value = std::stod(line, &used);
                if (used == line.size()) {
                    if (std::isfinite(value) && value >= 0.0) {
                        return value;
                    }
                    std::cout << "Error: Value must be a finite, non-negative number.\n";
                    continue;
                }
            } catch (const std::exception&) {
                // not a number: fall through to the error message
            }
            std::cout << "Error: Expected a valid number.\n";
        }
    }

    // Prompts repeatedly until a non-empty line of text is entered
    // changed: a line of only spaces counts as empty, and spaces at both ends are removed
    std::string promptString(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!readLine(line)) {
                return "0"; // the input ended, so stop asking
            }
            const std::string value = trim(line);
            if (!value.empty()) {
                return value;
            }
            std::cout << "Error: Input cannot be empty.\n";
        }
    }

    // Prints the shop's numbered menu options to standard output
    // changed: numbers and labels follow the project brief
    void renderMenu() const {
        std::cout << "\nAma's Mini Mart\n";
        std::cout << "1. Add New Product\n";
        std::cout << "2. Update Product Price\n";
        std::cout << "3. Update Product Quantity\n";
        std::cout << "4. Search for Product\n";
        std::cout << "5. Display All Products\n";
        std::cout << "6. Display Low-Stock Products\n";
        std::cout << "7. Process Customer Purchase\n";
        std::cout << "8. Display Sales Receipt\n";
        std::cout << "9. Exit\n";
    }

    // Routes the selected menu option to its corresponding action
    // changed: the cases follow the new menu order
    void dispatch(int choice) {
        switch (choice) {
        case 1:
            addProduct();
            break;
        case 2:
            updatePrice();
            break;
        case 3:
            updateQuantity();
            break;
        case 4:
            searchProduct();
            break;
        case 5:
            inventory_.displayAllProducts();
            break;
        case 6:
            if (!inventory_.displayLowStock()) {
                std::cout << "No low-stock products found.\n";
            }
            break;
        case 7:
            processPurchase();
            break;
        case 8:
            displayReceipts();
            break;
        default:
            std::cout << "Error: Invalid menu option.\n";
            break;
        }
    }

    // Prompts for a product ID and displays matching product details if found
    // changed: no longer const, because the prompt functions can now record the end of the input
    void searchProduct() {
        const std::string id = normalizeId(promptString("Enter product ID: "));
        if (!inventory_.searchByID(id)) {
            std::cout << "Product '" << id << "' was not found.\n";
        }
    }

    // Collects product details from the user and adds the new product to inventory
    void addProduct() {
        const std::string name = promptString("Enter product name: ");
        const double price = promptDouble("Enter unit price (GHS): ");
        const int quantity = promptInt("Enter quantity: ");

        // Reject negative quantities before adding to inventory
        if (quantity < 0) {
            std::cout << "Error: Quantity cannot be negative.\n";
            return;
        }
        // added: remember the ID the inventory will give the new product, to show it afterwards
        const std::string newId = inventory_.generateNextID();
        if (inventory_.addProduct(name, price, quantity)) {
            std::cout << "Product added successfully.\n";
            inventory_.searchByID(newId);
        } else {
            std::cout << "Error: Could not add the product.\n";
        }
    }

    // Updates the unit price of an existing product identified by ID
    void updatePrice() {
        const std::string id = normalizeId(promptString("Enter product ID: "));
        const double price = promptDouble("Enter new unit price (GHS): ");
        if (inventory_.updatePrice(id, price)) {
            std::cout << "Price updated successfully.\n";
            inventory_.searchByID(id); // added: show the updated product
        } else {
            std::cout << "Error: Product was not found.\n";
        }
    }

    // Updates the stock quantity of an existing product identified by ID
    void updateQuantity() {
        const std::string id = normalizeId(promptString("Enter product ID: "));
        const int quantity = promptInt("Enter new quantity: ");
        // Reject negative stock quantities
        if (quantity < 0) {
            std::cout << "Error: Quantity cannot be negative.\n";
            return;
        }
        if (inventory_.updateQuantity(id, quantity)) {
            std::cout << "Quantity updated successfully.\n";
            inventory_.searchByID(id); // added: show the updated product
        } else {
            std::cout << "Error: Product was not found.\n";
        }
    }

    // added: how many units of one product are already in the order
    static int quantityInOrder(const Order& order, const std::string& productId) {
        int total = 0;
        const std::vector<OrderItem>& items = order.getItems();
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i].getProductID() == productId) {
                total += items[i].getQuantity();
            }
        }
        return total;
    }

    // Builds a new customer order by repeatedly looking up products and quantities
    // changed: returns the finished order (or nullptr if nothing was ordered)
    std::unique_ptr<Order> createOrder() {
        const std::string customer = promptString("Enter customer name: ");
        if (inputClosed_) {
            return nullptr;
        }
        auto order = std::make_unique<Order>(customer);

        while (true) {
            const std::string id = normalizeId(promptString("Enter product ID (or 0 to finish): "));
            if (inputClosed_) {
                return nullptr;
            }
            // Sentinel value "0" ends item selection
            if (id == "0") {
                break;
            }

            Product product;
            if (!inventory_.getProduct(id, product)) {
                std::cout << "Product '" << id << "' was not found.\n";
            } else {
                const int quantity = promptInt("Enter quantity: ");
                if (inputClosed_) {
                    return nullptr;
                }
                // added: refuse more than the stock, counting what is already in this order
                const int alreadyOrdered = quantityInOrder(*order, product.getID());
                if (quantity > 0 && alreadyOrdered + quantity > product.getQuantity()) {
                    std::cout << "Error: not enough stock. " << product.getName()
                              << " has " << product.getQuantity() << " in stock";
                    if (alreadyOrdered > 0) {
                        std::cout << " (" << alreadyOrdered << " already in this order)";
                    }
                    std::cout << ".\n";
                } else if (!order->addItem(product, quantity)) {
                    std::cout << "Error: Quantity must be positive.\n";
                } else {
                    std::cout << "Item added to the order. Running total: GHS "
                              << std::fixed << std::setprecision(2) << order->getTotal() << "\n";
                }
            }

            const int continueChoice = promptInt("Add another item? (1=yes, 0=no): ");
            if (inputClosed_) {
                return nullptr;
            }
            if (continueChoice == 0) {
                break;
            }
        }

        // Discard empty orders so no zero-item order is completed
        if (order->getItems().empty()) {
            std::cout << "No items added. Order discarded.\n";
            return nullptr;
        }
        return order;
    }

    // Finalizes the order, deducts stock on success, and shows the receipt
    // changed: also creates, shows and saves the receipt with its discount
    void completeOrder(Order& order) {
        std::cout << "\nOrder summary:\n";
        order.displayOrder();

        std::string problem;
        if (!order.completeSale(inventory_, problem)) {
            std::cout << "\nCould not complete the sale:\n" << problem << "No stock was changed.\n";
            return;
        }
        std::cout << "\nSale completed. Stock has been updated.\n";

        // added: build the receipt (the Discount class works out the discount), show it and keep it
        Receipt receipt(order, nextTransactionNo_);
        ++nextTransactionNo_;
        receipt.display();
        receipts_.push_back(receipt);

        warnAboutLowStock(order);
    }

    // added: option 7, builds an order and completes the sale in one step
    void processPurchase() {
        std::unique_ptr<Order> order = createOrder();
        if (order) {
            completeOrder(*order);
        }
    }

    // added: after a sale, warns about any product that is now low in stock
    void warnAboutLowStock(const Order& order) const {
        const std::vector<OrderItem>& items = order.getItems();
        bool headingShown = false;
        for (size_t i = 0; i < items.size(); ++i) {
            Product product;
            if (inventory_.getProduct(items[i].getProductID(), product) &&
                product.getQuantity() <= LOW_STOCK_LIMIT) {
                if (!headingShown) {
                    std::cout << "\nLow-stock warning:\n";
                    headingShown = true;
                }
                std::cout << "  " << product.getName() << " now has only "
                          << product.getQuantity() << " left.\n";
            }
        }
    }

    // added: option 8, lists every sale made so far, then shows the receipt the user picks
    void displayReceipts() {
        if (receipts_.empty()) {
            std::cout << "No sales have been made yet.\n";
            return;
        }

        std::cout << "\n--- Sales Receipts ---\n";
        std::cout << std::left << std::setw(16) << "Transaction No"
                  << std::setw(24) << "Customer"
                  << std::right << std::setw(14) << "Amount (GHS)" << "\n";
        std::cout << std::string(54, '-') << "\n";

        double totalSales = 0.0;
        for (size_t i = 0; i < receipts_.size(); ++i) {
            std::cout << std::left << std::setw(16) << receipts_[i].getTransactionNo()
                      << std::setw(24) << receipts_[i].getCustomerName()
                      << std::right << std::setw(14) << std::fixed << std::setprecision(2)
                      << receipts_[i].getFinalAmount() << "\n";
            totalSales += receipts_[i].getFinalAmount();
        }
        std::cout << std::string(54, '-') << "\n";
        std::cout << std::left << std::setw(40) << "Total sales"
                  << std::right << std::setw(14) << totalSales << "\n\n";

        const int number = promptInt("Enter a transaction number (0 = most recent): ");
        if (inputClosed_) {
            return;
        }
        if (number == 0) {
            receipts_.back().display();
            return;
        }
        for (size_t i = 0; i < receipts_.size(); ++i) {
            if (receipts_[i].getTransactionNo() == number) {
                receipts_[i].display();
                return;
            }
        }
        std::cout << "Error: Transaction " << number << " was not found.\n";
    }
};
