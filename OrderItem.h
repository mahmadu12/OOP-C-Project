#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "Product.h"

class OrderItem
{
private:
    std::string productID;
    std::string productName;
    double unitPrice{0.0};
    int quantity{0};

public:
    // Builds an order item from a product and the quantity bought
    OrderItem(const Product &product, int qty)
    {
        productID = product.getID();
        productName = product.getName();
        unitPrice = product.getPrice();
        setQuantity(qty);
    }

    // Validated setter: a purchase must be at least 1
    bool setQuantity(int qty)
    {
        if (qty <= 0)
        {
            return false;
        }
        quantity = qty;
        return true;
    }

    // Getters
    std::string getProductID() const { 
        return productID; }
    std::string getProductName() const { 
        return productName; }
    double getUnitPrice() const { 
        return unitPrice; }
    int getQuantity() const { 
        return quantity; }

    // Subtotal for this item
    double getSubtotal() const { return unitPrice * quantity; }

    // One row of the order table
    void displayRow() const
    {
        std::cout << std::left
                  << std::setw(12) << productID
                  << std::setw(22) << productName
                  << std::right
                  << std::setw(10) << quantity
                  << std::setw(16) << std::fixed << std::setprecision(2) << unitPrice
                  << std::setw(14) << getSubtotal()
                  << '\n';
    }
};