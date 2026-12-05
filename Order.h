#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "OrderItem.h"

class Order
{
private:
    std::string customerName{"unknown"};
    std::vector<OrderItem> items;

    // Position of a product on this order, or -1 if it is not on it
    int findItemIndex(const std::string& id) const
    {
        for (size_t i = 0; i < items.size(); i++)
        {
            if (items[i].getProductID() == id)
            {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    // Constructor: an order starts empty, for one customer
    Order(std::string name)
    {
        setCustomerName(name);
    }

    // Validated setter
    bool setCustomerName(std::string name)
    {
        if (name.empty())
        {
            return false;
        }
        customerName = name;
        return true;
    }

    std::string getCustomerName() const { return customerName; }

    // Read-only access to the items (used by Receipt)
    const std::vector<OrderItem>& getItems() const { return items; }
    
    // Add a product to the order
    bool addItem(const Product& product, int quantity)
    {
        if (quantity <= 0)
        {
            return false;
        }

        int index = findItemIndex(product.getID());
        if (index != -1)
        {
            // already on the order: increase that line instead of adding a second one
            return items[index].setQuantity(items[index].getQuantity() + quantity);
        }

        items.push_back(OrderItem(product, quantity));
        return true;
    }

    // Total cost of all items
    double getTotal() const
    {
        double total = 0;
        for (size_t i = 0; i < items.size(); i++)
        {
            total += items[i].getSubtotal();
        }
        return total;
    }

    // Show the items purchased and the total
    void displayItems() const
    {
        std::cout << "Order for: " << customerName << "   (amounts in GHS)\n";
        std::cout << std::left
                  << std::setw(12) << "Product ID"
                  << std::setw(22) << "Product Name"
                  << std::right
                  << std::setw(10) << "Qty"
                  << std::setw(16) << "Unit Price"
                  << std::setw(14) << "Subtotal"
                  << '\n';
        std::cout << std::string(74, '-') << '\n';

        for (size_t i = 0; i < items.size(); i++)
        {
            items[i].displayRow();
        }

        std::cout << std::string(74, '*') << '\n';
        std::cout << std::left << std::setw(60) << "Total"      
                  << std::right << std::setw(14) << std::fixed << std::setprecision(2) << getTotal()
                  << '\n';
    }
};