#pragma once
// ============================================================================
//  OrderItem.h  -  Question 2(a), (c), (d)
//
//  An OrderItem is ONE LINE of a customer's purchase: which product, at what
//  price, and how many. It copies the product's details when it is created, so
//  a later price change cannot alter a sale that was already made.
// ============================================================================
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
    // Constructor: copies the product's details and stores the quantity bought
    OrderItem(const Product &product, int qty);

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
    std::string getProductID() const { return productID; }
    std::string getProductName() const { return productName; }
    double getUnitPrice() const { return unitPrice; }
    int getQuantity() const { return quantity; }

    // Subtotal for this line = unit price x quantity (Q2 d)
    double getSubtotal() const
    {
        return unitPrice * quantity;
    }

    // Print this line as one row of the order table
    void displayRow() const;
};

inline OrderItem::OrderItem(const Product &product, int qty)
{
    productID = product.getID();
    productName = product.getName();
    unitPrice = product.getPrice();
    setQuantity(qty); // goes through the check, so an invalid quantity is never stored
}

inline void OrderItem::displayRow() const
{
    // Columns: ID | Name | Qty | Unit Price | Subtotal (same order as the table heading)
    std::cout << std::left
              << std::setw(12) << productID
              << std::setw(22) << productName
              << std::right
              << std::setw(10) << quantity
              << std::setw(16) << std::fixed << std::setprecision(2) << unitPrice
              << std::setw(14) << getSubtotal()
              << '\n';
}
