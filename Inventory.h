#pragma once
// ============================================================================
//  Inventory.h  -  Question 1(d), (e), (f)
//
//  The Inventory manages ALL the products in the shop: add, update price,
//  update quantity, search, display, low-stock list, and the stock checks
//  used when a customer buys something.
// ============================================================================
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <cctype>
#include "Product.h"

// A product is "low in stock" when it has this many units or fewer (from the brief)
const int LOW_STOCK_LIMIT = 5;

class Inventory
{
private:
    std::vector<Product> products; // every product in the shop

    // Fill the inventory with the 8 sample products from the brief (Q1 f)
    void loadSampleProducts()
    {
        products = {
            {"P001", "Rice (5kg)", 120.00, 15},
            {"P002", "Cooking Oil (1L)", 45.00, 8},
            {"P003", "Sugar (1kg)", 18.00, 20},
            {"P004", "Milk (Tin)", 25.00, 5},
            {"P005", "Biscuit", 8.00, 30},
            {"P006", "Soft Drink", 12.00, 4},
            {"P007", "Sardine", 15.00, 12},
            {"P008", "Tomato Paste", 10.00, 18}};
    }

    // Convert a whole ID to upper case, so "p001" and "P001" are the same product
    std::string toUpper(std::string text) const
    {
        for (size_t i = 0; i < text.size(); i++)
        {
            text[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(text[i])));
        }
        return text;
    }

    // Position of a product in the list, or -1 if there is no such ID
    int findIndex(const std::string &id) const
    {
        std::string wanted = toUpper(id);
        for (int i = 0; i < static_cast<int>(products.size()); i++)
        {
            if (products[i].getID() == wanted)
            {
                return i;
            }
        }
        return -1;
    }

    // Print the table heading used by every product display
    void printHeader() const;

public:
    Inventory();

    // ---- Update operations (return false if the ID is unknown or the value is invalid) ----
    bool updatePrice(const std::string &id, double newPrice);
    bool updateQuantity(const std::string &id, int newQuantity);

    // ---- Lookup operations ----
    bool idExists(const std::string &id) const;
    bool searchByID(const std::string &id) const; // prints the product if found

    // Builds the next free ID (P009, P010, ...); never returns one that is taken,
    // which is how duplicate product IDs are prevented
    std::string generateNextID() const;

    // Add a new product; false if the name is empty or the price/quantity is negative
    bool addProduct(std::string name, double price, int quantity);

    // ---- Display operations ----
    void displayAllProducts() const;
    bool displayLowStock() const; // false if there is nothing to show

    // ---- Used when processing a sale (Question 2) ----
    // Gives the caller a copy of the product with this ID (false if there is none)
    bool getProduct(const std::string &id, Product &result) const;

    // True only if the product exists and at least this many units are in stock
    bool hasStock(const std::string &id, int quantity) const;

    // Takes units out of stock (false if the ID is unknown or there is not enough)
    bool reduceStock(const std::string &id, int quantity);
};

// ----------------------------------------------------------------------------
//  Definitions placed outside the class (marked inline so the header is safe
//  to include)
// ----------------------------------------------------------------------------

inline Inventory::Inventory()
{
    loadSampleProducts();
}

inline void Inventory::printHeader() const
{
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

inline bool Inventory::updatePrice(const std::string &id, double newPrice)
{
    int index = findIndex(id);
    if (index == -1)
    {
        return false;
    }
    return products[index].setPrice(newPrice); // the Product rejects negative prices
}

inline bool Inventory::updateQuantity(const std::string &id, int newQuantity)
{
    int index = findIndex(id);
    if (index == -1)
    {
        return false;
    }
    return products[index].setQuantity(newQuantity); // the Product rejects negative quantities
}

inline bool Inventory::idExists(const std::string &id) const
{
    return findIndex(id) != -1;
}

inline bool Inventory::searchByID(const std::string &id) const
{
    int index = findIndex(id);
    if (index == -1)
    {
        return false;
    }
    printHeader();
    products[index].displayItem();
    return true;
}

inline std::string Inventory::generateNextID() const
{
    int number = static_cast<int>(products.size()) + 1;
    std::string id;
    do
    {
        // build P001, P010, P100 style IDs
        id = "P";
        if (number < 10)
        {
            id += "00";
        }
        else if (number < 100)
        {
            id += "0";
        }
        id += std::to_string(number);
        number++;
    } while (idExists(id)); // keep going until the ID is free
    return id;
}

inline bool Inventory::addProduct(std::string name, double price, int quantity)
{
    // Build the product first; it is only stored if every value is valid
    Product newProduct(generateNextID(), "unknown");
    if (!newProduct.setName(name) ||
        !newProduct.setPrice(price) ||
        !newProduct.setQuantity(quantity))
    {
        return false;
    }
    products.push_back(newProduct);
    return true;
}

inline void Inventory::displayAllProducts() const
{
    printHeader();
    for (size_t i = 0; i < products.size(); ++i)
    {
        products[i].displayItem();
    }
}

inline bool Inventory::displayLowStock() const
{
    bool found = false;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getQuantity() <= LOW_STOCK_LIMIT)
        {
            if (!found)
            {
                printHeader(); // print the heading once, before the first row
                found = true;
            }
            products[i].displayItem();
        }
    }
    return found;
}

inline bool Inventory::getProduct(const std::string &id, Product &result) const
{
    int index = findIndex(id);
    if (index == -1)
    {
        return false;
    }
    result = products[index];
    return true;
}

inline bool Inventory::hasStock(const std::string &id, int quantity) const
{
    int index = findIndex(id);
    if (index == -1 || quantity <= 0)
    {
        return false;
    }
    return products[index].getQuantity() >= quantity;
}

inline bool Inventory::reduceStock(const std::string &id, int quantity)
{
    int index = findIndex(id);
    if (index == -1 || quantity <= 0)
    {
        return false;
    }
    // setQuantity refuses a negative result, so stock can never go below zero
    return products[index].setQuantity(products[index].getQuantity() - quantity);
}
