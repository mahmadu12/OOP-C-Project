#include <iostream>
#include "Inventory.h"

int main()
{
    Inventory inventory;

    int choice;
    do
    {
        std::cout << "\n1. Show inventory\n2. Add product\n3. Search by ID\n"
                     "0. Exit\nChoice: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice)
        {
        case 1:
            inventory.displayAll();
            break;

        case 2:
        {
            std::string name;
            double price;
            int quantity;

            std::string newID = inventory.generateNextID();
            std::cout << "New product ID: " << newID << '\n';

            std::cout << "Enter product name: ";
            std::getline(std::cin, name);
            std::cout << "Enter product price: ";
            std::cin >> price;
            std::cin.ignore();
            std::cout << "Enter product quantity: ";
            std::cin >> quantity;
            std::cin.ignore();

            if (inventory.addProduct(name, price, quantity))
            {
                std::cout << "Product added with ID " << newID << ".\n";
            }
            else
            {
                std::cout << "Could not add: name empty, or price/quantity negative.\n";
            }
            break;
        }

        case 3:
        {
            std::string id;
            std::cout << "Enter product ID: ";
            std::getline(std::cin, id);

            if (!inventory.searchByID(id))
            {
                std::cout << "No product with ID " << id << " found.\n";
            }
            break;
        }

        case 0:
            std::cout << "Goodbye.\n";
            break;

        default:
            std::cout << "Unknown option.\n";
        }
    } while (choice != 0);

    return 0;
}