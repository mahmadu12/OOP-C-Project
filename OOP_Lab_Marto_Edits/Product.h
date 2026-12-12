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

    Product();
    Product(const std::string& item_id, const std::string& item_name); 
    Product(const std::string& item_id, const std::string& item_name, double item_price, int item_quantity);

    
    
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
        
    bool setQuantity(int quantity){
        if (quantity < 0){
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

    // Display product information
    void displayItem() const;
};

//defined outside the class to avoid cluttering the class definition
Product::Product()
    :Product("unknown", "unknown", 0.0, 0) {}

Product::Product(const std::string& item_id, const std::string& item_name)
    : Product(item_id, item_name, 0.0, 0) {}

Product::Product(const std::string& item_id, const std::string& item_name, double item_price, int item_quantity)
    : pdt_ID(item_id)
{
    setName(item_name);
    setPrice(item_price);
    setQuantity(item_quantity);
}

void Product::displayItem() const
{
    std::cout   << std::left 
                << std::setw(12) << pdt_ID
                << std::setw(22) << pdt_Name
                << std::right
                << std::setw(18) <<std::fixed << std::setprecision(2) << pdt_Price
                << std::setw(12) << pdt_Quantity 
                << "\n";
    
}