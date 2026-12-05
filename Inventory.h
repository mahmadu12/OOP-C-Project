#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include "Product.h"

const int LOW_STOCK_LIMIT = 5;

class Inventory {
private:
    std::vector<Product> products;

    void loadSampleData() {
        products = {
            {"P001", "Rice (5kg)", 120.00, 15},
            {"P002", "Cooking Oil (1L)", 45.00, 8},
            {"P003", "Sugar (1kg)", 18.00, 20},
            {"P004", "Milk (Tin)", 25.00, 5},
            {"P005", "Biscuit", 8.00, 30},
            {"P006", "Soft Drink", 12.00, 4},
            {"P007", "Sardine", 15.00, 12},
            {"P008", "Tomato Paste", 10.00, 18}
        };
    }

    std::string toUpper(std::string text) const {
        for (size_t i = 0; i < text.size(); i++) {
            text[i] = std::toupper(static_cast<unsigned char>(text[i]));
        }
        return text;
    }

    int findIndex(const std::string& id) const {
        std::string wanted = toUpper(id);
        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getID() == wanted) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void printHeader() const {
        std::cout << std::string(64, '*') << '\n';
        std::cout << std::left
                  << std::setw(12) << "Product ID"
                  << std::setw(22) << "Product Name"
                  << std::right
                  << std::setw(18) << "Unit Price (GHS)"
                  << std::setw(12) << "Quantity"
                  << '\n';
        std::cout << std::string(64, '*') << '\n';
    }

public:
    Inventory() {
        loadSampleData();
    }

        bool idExists(const std::string& id) const {
        return findIndex(id) != -1;
    }

    // Gives the caller a copy of the product with this ID (false if there is none)
    bool getProduct(const std::string& id, Product& result) const {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        result = products[index];
        return true;
    }

    // True only if the product exists and at least this many units are in stock
    bool hasStock(const std::string& id, int quantity) const {
        int index = findIndex(id);
        if (index == -1 || quantity <= 0) {
            return false;
        }
        return products[index].getQuantity() >= quantity;
    }

    // Takes units out of stock (false if the ID is unknown or there is not enough)
bool reduceStock(const std::string& id, int quantity) {
    int index = findIndex(id);
    if (index == -1 || quantity <= 0) {
        return false;
    }
    return products[index].setQuantity(products[index].getQuantity() - quantity);
}

    // Builds the next free ID (P009, P010, ...) and never returns one that is taken
    std::string generateNextID() const {
        int number = products.size() + 1;
        std::string id;
        do {
            id = "P";
            if (number < 10) {
                id += "00";
            } else if (number < 100) {
                id += "0";
            }
            id += std::to_string(number);
            number++;
        } while (idExists(id));
        return id;
    }

    bool addProduct(std::string name, double price, int quantity) {
        Product newProduct(generateNextID(), "unknown");

        if (!newProduct.setName(name) ||
            !newProduct.setPrice(price) ||
            !newProduct.setQuantity(quantity)) {
            return false;
        }

        products.push_back(newProduct);
        return true;
    }

    bool updatePrice(const std::string& id, double newPrice) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        return products[index].setPrice(newPrice);
    }

    bool updateQuantity(const std::string& id, int newQuantity) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        return products[index].setQuantity(newQuantity);
    }

    bool searchByID(const std::string& id) const {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        printHeader();
        products[index].displayItem();
        return true;
    }

    void displayAll() const {
        printHeader();
        for (size_t i = 0; i < products.size(); i++) {
            products[i].displayItem();
        }
    }

    bool displayLowStock() const {
        bool found = false;
        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getQuantity() <= LOW_STOCK_LIMIT) {
                if (!found) {
                    printHeader();
                    found = true;
                }
                products[i].displayItem();
            }
        }
        return found;
    }
};