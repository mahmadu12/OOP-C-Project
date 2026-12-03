#include <iostream>
#include <string>
#include <vector>
#include "Product.h"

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

    std::string generateNextID() const {
        int number = products.size() + 1;
        std::string id = "P";
        if (number < 10) {
            id += "00";
        } else if (number < 100) {
            id += "0";
        }
        id += std::to_string(number);
        return id;
    }

    int findIndex(const std::string& id) const {
        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getID() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void printHeader() const {
        std::cout << std::left
                  << std::setw(12) << "Product ID"
                  << std::setw(22) << "Product Name"
                  << std::right
                  << std::setw(18) << "Unit Price (GHS)"
                  << std::setw(12) << "Quantity"
                  << '\n';
        std::cout << std::string(64, '-') << '\n';
    }

public:
    Inventory() {
        loadSampleData();
    }

    void displayAll() const {
        printHeader();
        for (size_t i = 0; i < products.size(); i++) {
            products[i].displayItem();
        }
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
};