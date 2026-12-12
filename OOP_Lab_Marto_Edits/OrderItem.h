#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "Product.h"

class OrderItem{
    private:
        std::string productID;
        std::string productName;
        double unitPrice{0.0};
        int quantity{0};

    public:

    //the Constructor
    OrderItem(const Product& product, int qty);

    //Valoidated Setters
    bool setQuantity(int qty){
        if (qty < 0){
            return false;
        }
        this->quantity = qty;
        return true;
    }

    //Getters
    std::string getProductID() const { return productID; }
    std::string getProductName() const { return productName; }
    double getUnitPrice() const { return unitPrice; }
    int getQuantity() const { return quantity; }

    //Subtotal calculation for the order item
    double getSubtotal() const {
        return unitPrice * quantity;
    }

    //display one row of the order item in a formatted manner
    void displayRow() const;
};


OrderItem::OrderItem(const Product& product, int qty) {
    productID = product.getID();
    productName = product.getName();
    unitPrice = product.getPrice();
    this->quantity = qty;
}

void OrderItem::displayRow() const {
    std::cout << std::left 
            << std::setw(12) << productID
              << std::setw(22) << productName
              << std::right 
              << std::setw(10) << std::fixed << std::setprecision(2) << unitPrice
              << std::setw(16) << quantity
              << std::setw(14) << getSubtotal() 
              << "\n";
}