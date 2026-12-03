#include <iostream>
#include <string>
#include <iomanip>
#include <vector>

class Inventory
{
private:
    std::string pdt_ID;
    std::string pdt_Name;
    double pdt_Price;
    int pdt_Quantity;

public:
    // Master Constructor
    Inventory(std::string item_ID, std::string item_Name, double item_Price, int item_Quantity)
    {
        pdt_ID = item_ID;
        pdt_Name = item_Name;
        pdt_Price = item_Price;
        pdt_Quantity = item_Quantity;
    }

    // Default Constructor (takes no arguments)
    Inventory() : Inventory("unknown", "unknown", 0.0, 0) {};

    Inventory(std::string item_ID, std::string item_Name) : Inventory(item_ID, item_Name, 0.0, 0) {}

    // setters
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

    // getters
    std::string getID() const { return pdt_ID; }
    std::string getName() const { return pdt_Name; }
    double getPrice() const { return pdt_Price; }
    int getQuantity() const { return pdt_Quantity; }

    static void addItem(std::vector<Inventory> &items);

    static void searchByID(const std::vector<Inventory> &items);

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

void displayAll(const std::vector<Inventory> &items)
{
    std::cout << std::left
              << std::setw(12) << "Product ID"
              << std::setw(22) << "Product Name"
              << std::right
              << std::setw(18) << "Unit Price (GHS)"
              << std::setw(12) << "Quantity"
              << '\n';
    std::cout << std::string(64, '-') << '\n';

    for (size_t i = 0; i < items.size(); i++)
    {
        items[i].displayItem();
    }
}

void Inventory::addItem(std::vector<Inventory> &items)
{
    std::string id, name;
    double price;
    int quantity;

    // auto generate ID
    int number = items.size() + 1;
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

    // create the item with just the ID filled in
    Inventory newItem(id, "unknown");

    // name
    std::cout << "Enter product name: ";
    std::getline(std::cin, name);
    while (!newItem.setName(name))
    {
        std::cout << "Name cannot be empty. Enter product name: ";
        std::getline(std::cin, name);
    }

    // price
    std::cout << "Enter product price: ";
    std::cin >> price;
    std::cin.ignore();
    while (!newItem.setPrice(price))
    {
        std::cout << "Price cannot be negative. Enter product price: ";
        std::cin >> price;
        std::cin.ignore();
    }

    // quantity
    std::cout << "Enter product quantity: ";
    std::cin >> quantity;
    std::cin.ignore();
    while (!newItem.setQuantity(quantity))
    {
        std::cout << "Quantity cannot be negative. Enter product quantity: ";
        std::cin >> quantity;
        std::cin.ignore();
    }

    // add the finished item to the vector
    items.push_back(newItem);
    std::cout << "Added " << id << " - " << newItem.getName() << '\n';
}

void Inventory::searchByID(const std::vector<Inventory> &items)
{
    std::string id;
    std::cout << "Enter product ID: ";
    std::getline(std::cin, id);

    for (size_t i = 0; i < items.size(); i++)
    {
        if (items[i].getID() == id)
        {
            items[i].displayItem();
            return; // found it, stop here
        }
    }
    std::cout << "No item with ID " << id << " found.\n";
}

int main()
{

    std::vector<Inventory> inventory = {
        {"P001", "Rice (5kg)", 120.00, 15},
        {"P002", "Cooking Oil (1L)", 45.00, 8},
        {"P003", "Sugar (1kg)", 18.00, 20},
        {"P004", "Milk (Tin)", 25.00, 5},
        {"P005", "Biscuit", 8.00, 30},
        {"P006", "Soft Drink", 12.00, 4},
        {"P007", "Sardine", 15.00, 12},
        {"P008", "Tomato Paste", 10.00, 18}};

    // inventory[0].displayItem();

    // displayAll(inventory, 8);

    int choice;
    do
    {
        std::cout << "\n1. Show inventory\n2. Add item\n3. Search by ID\n"
                     "\n0. Exit\nChoice: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice)
        {
        case 1:
            displayAll(inventory);
            break;
        case 2:
            Inventory::addItem(inventory);
            break;
        case 3:
            Inventory::searchByID(inventory);
            break;
        case 0:
            std::cout << "Goodbye.\n";
            break;
        default:
            std::cout << "Unknown option.\n";
        }
    } while (choice != 0);

    return 0;
}