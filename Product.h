#pragma once
#include <iostream>
#include <string>
#include <iomanip>

class Product
{
private:
    std::string pdt_ID;
    std::string pdt_Name{"unknown"};
    double pdt_Price{0.0};
    int pdt_Quantity{0};

public:
    // Master Constructor
    Product(std::string item_ID, std::string item_Name, double item_Price, int item_Quantity)
    {
        pdt_ID = item_ID;
        setName(item_Name);
        setPrice(item_Price);
        setQuantity(item_Quantity);
    }

    // Default Constructor (takes no arguments)
    Product() : Product("unknown", "unknown", 0.0, 0) {}

    // ID and name only
    Product(std::string item_ID, std::string item_Name) : Product(item_ID, item_Name, 0.0, 0) {}

    // Setters (validated)
    bool setName(std::string name)
    {
        if (name.empty())
        {
            return false;
        }
        pdt_Name = name;
        return true;
    }

    bool setPrice(double price)
    {
        if (price < 0)
        {
            return false;
        }
        pdt_Price = price;
        return true;
    }

    bool setQuantity(int quantity)
    {
        if (quantity < 0)
        {
            return false;
        }
        pdt_Quantity = quantity;
        return true;
    }

    // Getters
    std::string getID() const { return pdt_ID; }
    std::string getName() const { return pdt_Name; }
    double getPrice() const { return pdt_Price; }
    int getQuantity() const { return pdt_Quantity; }

    // Display one product as a table row
    void displayItem() const
    {
        std::cout << std::left
                  << std::setw(12) << pdt_ID
                  << std::setw(22) << pdt_Name
                  << std::right
                  << std::setw(18) << std::fixed << std::setprecision(2) << pdt_Price
                  << std::setw(12) << pdt_Quantity
                  << '\n';
    }
};