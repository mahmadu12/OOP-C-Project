#pragma once
// ============================================================================
//  Product.h  -  Question 1(a), (b), (c)
//
//  A Product represents ONE item sold in Ama's Mini Mart.
//  Encapsulation: every attribute is private. The rest of the program can only
//  read them through getters and change them through validated setters, so a
//  product can never hold a negative price or quantity, or an empty name.
// ============================================================================
#include <iostream>
#include <string>
#include <iomanip>

class Product
{
private:
    // Attributes (private = hidden from the rest of the program)
    std::string pdt_ID;
    std::string pdt_Name{"unknown"};
    double pdt_Price{0.0};
    int pdt_Quantity{0};

public:
    // ---- Constructors (defined below the class to keep the class readable) ----
    Product();                                                       // default: "unknown" product
    Product(const std::string &item_id, const std::string &item_name); // ID and name only
    Product(const std::string &item_id, const std::string &item_name,
            double item_price, int item_quantity);                   // full constructor

    // ---- Validated setters: each returns false and changes nothing if the value is invalid ----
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

    // ---- Getters (const: they can read the object but never change it) ----
    std::string getID() const { return pdt_ID; }
    std::string getName() const { return pdt_Name; }
    double getPrice() const { return pdt_Price; }
    int getQuantity() const { return pdt_Quantity; }

    // Print this product as one row of the products table
    void displayItem() const;
};

// ----------------------------------------------------------------------------
//  Definitions placed outside the class to avoid cluttering the class
//  definition. They are marked "inline" so the header can be included safely.
// ----------------------------------------------------------------------------

// Default constructor: delegates to the full constructor
inline Product::Product()
    : Product("unknown", "unknown", 0.0, 0) {}

// ID and name only: price and quantity start at zero
inline Product::Product(const std::string &item_id, const std::string &item_name)
    : Product(item_id, item_name, 0.0, 0) {}

// Full constructor: the values go through the setters, so the same checks
// apply when an object is created as when it is changed later
inline Product::Product(const std::string &item_id, const std::string &item_name,
                        double item_price, int item_quantity)
    : pdt_ID(item_id)
{
    setName(item_name);
    setPrice(item_price);
    setQuantity(item_quantity);
}

inline void Product::displayItem() const
{
    std::cout << std::left
              << std::setw(12) << pdt_ID
              << std::setw(22) << pdt_Name
              << std::right
              << std::setw(18) << std::fixed << std::setprecision(2) << pdt_Price
              << std::setw(12) << pdt_Quantity
              << '\n';
}
