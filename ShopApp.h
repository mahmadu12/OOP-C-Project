#pragma once
// ============================================================================
//  ShopApp.h  -  Question 4: System Integration and Demonstration
//
//  ShopApp is the "application" class. It owns the shop's Inventory and the
//  list of receipts, shows the menu, and connects every other class:
//
//      Product    -> one product (data + validation)
//      Inventory  -> all products (add, update, search, stock)
//      OrderItem  -> one line of a customer's purchase
//      Order      -> a customer's purchase (checks stock, reduces stock)
//      Discount   -> the discount policy (0%, 5%, 10%)
//      Receipt    -> the printed receipt for a finished sale
//
//  main() only has to create a ShopApp and call run(), so the whole system is
//  NOT implemented inside main(), as the brief requires.
// ============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include "Inventory.h"
#include "Order.h"
#include "Receipt.h"

class ShopApp
{
private:
    // ------------------------------------------------------------------
    //  Data owned by the application
    // ------------------------------------------------------------------
    Inventory inventory;              // all products; starts with the 8 sample products
    std::vector<Receipt> receipts;    // one receipt for every completed sale
    int nextTransactionNo{1001};      // transaction number given to the next sale
    bool inputClosed{false};          // true if the keyboard input ended (e.g. Ctrl+D)

    // ==================================================================
    //  SAFE INPUT HELPERS
    //  Typing letters when a number is expected used to make the old menu
    //  loop forever. These helpers read a whole line as text and only
    //  accept it if it is really a number, so bad input can never break
    //  the program.
    // ==================================================================

    // Remove spaces and tabs from both ends of a piece of text
    static std::string trim(const std::string &text)
    {
        const std::string spaces = " \t\r\n";
        size_t first = text.find_first_not_of(spaces);
        if (first == std::string::npos)
        {
            return ""; // the text was empty or only spaces
        }
        size_t last = text.find_last_not_of(spaces);
        return text.substr(first, last - first + 1);
    }

    // Convert text to a whole number. Returns false if the text is not
    // completely a whole number (so "12abc" and "3.5" are both rejected).
    static bool parseInt(const std::string &text, int &value)
    {
        try
        {
            size_t used = 0;
            int number = std::stoi(text, &used);
            if (used != text.size())
            {
                return false; // there was extra text after the number
            }
            value = number;
            return true;
        }
        catch (...)
        {
            return false; // not a number, or too large for an int
        }
    }

    // Convert text to a decimal number (same strictness as parseInt)
    static bool parseDouble(const std::string &text, double &value)
    {
        try
        {
            size_t used = 0;
            double number = std::stod(text, &used);
            if (used != text.size() || !std::isfinite(number))
            {
                return false; // extra text, or values such as "nan" / "inf"
            }
            value = number;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    // Show a prompt and read one line of text.
    // Returns false only if the input has ended (nothing more can be read).
    bool readLine(const std::string &prompt, std::string &text)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, text))
        {
            inputClosed = true; // lets run() stop instead of looping forever
            text = "";
            return false;
        }
        text = trim(text);
        return true;
    }

    // Keep asking until the user types a whole number
    bool readInt(const std::string &prompt, int &value)
    {
        std::string text;
        while (true)
        {
            if (!readLine(prompt, text))
            {
                return false;
            }
            if (parseInt(text, value))
            {
                return true;
            }
            std::cout << "Invalid input: please enter a whole number (for example 3).\n";
        }
    }

    // Keep asking until the user types a decimal number
    bool readDouble(const std::string &prompt, double &value)
    {
        std::string text;
        while (true)
        {
            if (!readLine(prompt, text))
            {
                return false;
            }
            if (parseDouble(text, value))
            {
                return true;
            }
            std::cout << "Invalid input: please enter a number (for example 12.50).\n";
        }
    }

    // ==================================================================
    //  SMALL HELPERS USED BY THE PURCHASE
    // ==================================================================

    // How many units of a product are already in this order?
    // Needed so a customer cannot add 5 + 5 of something that has only 8.
    static int quantityInOrder(const Order &order, const std::string &id)
    {
        const std::vector<OrderItem> &items = order.getItems();
        for (size_t i = 0; i < items.size(); i++)
        {
            if (items[i].getProductID() == id)
            {
                return items[i].getQuantity();
            }
        }
        return 0;
    }

    // After a sale, warn Ama about any product that is now low in stock
    void warnAboutLowStock(const Order &order) const
    {
        const std::vector<OrderItem> &items = order.getItems();
        bool headingShown = false;

        for (size_t i = 0; i < items.size(); i++)
        {
            Product product;
            if (inventory.getProduct(items[i].getProductID(), product) &&
                product.getQuantity() <= LOW_STOCK_LIMIT)
            {
                if (!headingShown)
                {
                    std::cout << "\nLow-stock warning:\n";
                    headingShown = true;
                }
                std::cout << " - " << product.getName() << " now has only "
                          << product.getQuantity() << " left.\n";
            }
        }
    }

    // ==================================================================
    //  MENU
    // ==================================================================

    void showMenu() const
    {
        std::cout << "\n==================== " << SHOP_NAME << " ====================\n"
                  << "1. Add New Product\n"
                  << "2. Update Product Price\n"
                  << "3. Update Product Quantity\n"
                  << "4. Search for Product\n"
                  << "5. Display All Products\n"
                  << "6. Display Low-Stock Products\n"
                  << "7. Process Customer Purchase\n"
                  << "8. Display Sales Receipt\n"
                  << "9. Exit\n";
    }

    // ------------------------------------------------------------------
    //  Option 1: Add New Product
    //  Duplicate IDs are impossible: the Inventory creates the ID itself
    //  (P009, P010, ...) and never gives out one that is already taken.
    // ------------------------------------------------------------------
    void handleAddProduct()
    {
        std::string name;
        double price;
        int quantity;

        std::cout << "\n--- Add New Product ---\n";
        std::cout << "New product ID: " << inventory.generateNextID() << '\n';

        if (!readLine("Enter product name: ", name))
        {
            return;
        }
        if (name.empty())
        {
            std::cout << "Error: the product name cannot be empty. Nothing was added.\n";
            return;
        }

        if (!readDouble("Enter unit price (GHS): ", price))
        {
            return;
        }
        if (price < 0)
        {
            std::cout << "Error: the price cannot be negative. Nothing was added.\n";
            return;
        }

        if (!readInt("Enter quantity in stock: ", quantity))
        {
            return;
        }
        if (quantity < 0)
        {
            std::cout << "Error: the quantity cannot be negative. Nothing was added.\n";
            return;
        }

        // Remember the ID first, because addProduct() will use it up
        std::string newID = inventory.generateNextID();
        if (inventory.addProduct(name, price, quantity))
        {
            std::cout << "Product added successfully.\n";
            inventory.searchByID(newID); // show the new product as a table row
        }
        else
        {
            std::cout << "Error: the product could not be added.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 2: Update Product Price
    // ------------------------------------------------------------------
    void handleUpdatePrice()
    {
        std::string id;
        double price;

        std::cout << "\n--- Update Product Price ---\n";
        if (!readLine("Enter product ID: ", id))
        {
            return;
        }
        if (!inventory.idExists(id))
        {
            std::cout << "Error: no product with ID '" << id << "' was found.\n";
            return;
        }

        if (!readDouble("Enter new unit price (GHS): ", price))
        {
            return;
        }
        if (price < 0)
        {
            std::cout << "Error: the price cannot be negative. The price was not changed.\n";
            return;
        }

        if (inventory.updatePrice(id, price))
        {
            std::cout << "Price updated successfully.\n";
            inventory.searchByID(id);
        }
        else
        {
            std::cout << "Error: the price could not be updated.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 3: Update Product Quantity
    // ------------------------------------------------------------------
    void handleUpdateQuantity()
    {
        std::string id;
        int quantity;

        std::cout << "\n--- Update Product Quantity ---\n";
        if (!readLine("Enter product ID: ", id))
        {
            return;
        }
        if (!inventory.idExists(id))
        {
            std::cout << "Error: no product with ID '" << id << "' was found.\n";
            return;
        }

        if (!readInt("Enter new quantity in stock: ", quantity))
        {
            return;
        }
        if (quantity < 0)
        {
            std::cout << "Error: the quantity cannot be negative. The stock was not changed.\n";
            return;
        }

        if (inventory.updateQuantity(id, quantity))
        {
            std::cout << "Quantity updated successfully.\n";
            inventory.searchByID(id);
        }
        else
        {
            std::cout << "Error: the quantity could not be updated.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 4: Search for Product (by product ID)
    // ------------------------------------------------------------------
    void handleSearch()
    {
        std::string id;

        std::cout << "\n--- Search for Product ---\n";
        if (!readLine("Enter product ID: ", id))
        {
            return;
        }
        if (!inventory.searchByID(id))
        {
            std::cout << "Error: no product with ID '" << id << "' was found.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 5: Display All Products
    // ------------------------------------------------------------------
    void handleDisplayAll() const
    {
        std::cout << "\n--- All Products ---\n";
        inventory.displayAllProducts();
    }

    // ------------------------------------------------------------------
    //  Option 6: Display Low-Stock Products (5 or fewer units)
    // ------------------------------------------------------------------
    void handleLowStock() const
    {
        std::cout << "\n--- Low-Stock Products (" << LOW_STOCK_LIMIT << " or fewer units) ---\n";
        if (!inventory.displayLowStock())
        {
            std::cout << "No products are low in stock.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 7: Process Customer Purchase
    //
    //  Step by step:
    //   1. Ask for the customer's name and create an empty Order.
    //   2. Keep adding items. Each item is checked against the stock
    //      (including what is already in this order).
    //   3. When the customer is done, Order::completeSale() checks ALL
    //      items again and only then reduces the stock. If anything is
    //      short, the sale is cancelled and NO stock changes.
    //   4. On success, a Receipt is created, shown and saved.
    // ------------------------------------------------------------------
    void handleProcessPurchase()
    {
        std::string customer;

        std::cout << "\n--- Process Customer Purchase ---\n";

        // Step 1: customer name (must not be empty)
        do
        {
            if (!readLine("Customer name: ", customer))
            {
                return;
            }
            if (customer.empty())
            {
                std::cout << "Error: the customer name cannot be empty.\n";
            }
        } while (customer.empty());

        Order order(customer);

        // Step 2: add items until the user types 0
        while (true)
        {
            std::string id;
            int quantity;
            Product product;

            if (!readLine("Product ID to buy (type 0 to finish): ", id))
            {
                return;
            }
            if (id == "0")
            {
                break; // the customer has finished choosing
            }
            if (id.empty())
            {
                continue; // just pressed Enter: ask again
            }

            // Does this product exist? getProduct() gives us a copy of it.
            if (!inventory.getProduct(id, product))
            {
                std::cout << "Error: no product with ID '" << id << "' was found.\n";
                continue;
            }

            if (!readInt("Quantity of " + product.getName() + ": ", quantity))
            {
                return;
            }
            if (quantity <= 0)
            {
                std::cout << "Error: the quantity must be at least 1.\n";
                continue;
            }

            // Stock check: what is already in the order plus what is
            // being added now must not be more than what the shop has.
            int alreadyInOrder = quantityInOrder(order, product.getID());
            if (!inventory.hasStock(id, alreadyInOrder + quantity))
            {
                std::cout << "Error: not enough stock. " << product.getName()
                          << " has " << product.getQuantity() << " in stock";
                if (alreadyInOrder > 0)
                {
                    std::cout << " and " << alreadyInOrder << " are already in this order";
                }
                std::cout << ".\n";
                continue;
            }

            if (order.addItem(product, quantity))
            {
                std::cout << "Added " << quantity << " x " << product.getName()
                          << ".  Running total: GHS " << std::fixed << std::setprecision(2)
                          << order.getTotal() << '\n';
            }
            else
            {
                std::cout << "Error: the item could not be added.\n";
            }
        }

        // Nothing was chosen: there is nothing to sell
        if (order.getItems().empty())
        {
            std::cout << "No items were added. The purchase was cancelled.\n";
            return;
        }

        // Show what the customer is buying before the sale is finalised
        std::cout << "\nOrder summary:\n";
        order.displayOrder();

        // Step 3: final stock check and stock reduction (all-or-nothing)
        std::string problem;
        if (order.completeSale(inventory, problem))
        {
            // Step 4: create, show and keep the receipt
            Receipt receipt(order, nextTransactionNo);
            nextTransactionNo++;
            receipts.push_back(receipt);

            std::cout << "\nSale completed. Stock has been updated.\n";
            receipt.display();
            warnAboutLowStock(order);
        }
        else
        {
            std::cout << "\nSale NOT completed:\n"
                      << problem
                      << "No stock was changed.\n";
        }
    }

    // ------------------------------------------------------------------
    //  Option 8: Display Sales Receipt
    //  Lists every sale made in this session, then shows the one the
    //  user chooses.
    // ------------------------------------------------------------------
    void handleDisplayReceipt()
    {
        std::cout << "\n--- Sales Receipts ---\n";

        if (receipts.empty())
        {
            std::cout << "No sales have been made yet. Use option 7 to process a purchase.\n";
            return;
        }

        // A short list of all sales, with the day's total at the bottom
        double totalSales = 0.0;
        std::cout << std::left
                  << std::setw(16) << "Transaction No"
                  << std::setw(24) << "Customer"
                  << std::right << std::setw(16) << "Amount (GHS)" << '\n'
                  << std::string(56, '-') << '\n';

        for (size_t i = 0; i < receipts.size(); i++)
        {
            std::cout << std::left
                      << std::setw(16) << receipts[i].getTransactionNo()
                      << std::setw(24) << receipts[i].getCustomerName()
                      << std::right << std::setw(16) << std::fixed << std::setprecision(2)
                      << receipts[i].getFinalAmount() << '\n';
            totalSales += receipts[i].getFinalAmount();
        }

        std::cout << std::string(56, '-') << '\n'
                  << std::left << std::setw(40) << "Total sales"
                  << std::right << std::setw(16) << totalSales << '\n';

        // Ask which receipt to show (0 means the most recent one)
        int number;
        if (!readInt("\nEnter a transaction number (0 = most recent): ", number))
        {
            return;
        }

        if (number == 0)
        {
            receipts.back().display();
            return;
        }

        for (size_t i = 0; i < receipts.size(); i++)
        {
            if (receipts[i].getTransactionNo() == number)
            {
                receipts[i].display();
                return;
            }
        }
        std::cout << "Error: no receipt with transaction number " << number << " was found.\n";
    }

public:
    // ------------------------------------------------------------------
    //  run(): the main loop. Shows the menu, reads a choice and calls the
    //  matching handler, until the user chooses 9 (Exit).
    // ------------------------------------------------------------------
    void run()
    {
        std::cout << "Welcome to " << SHOP_NAME
                  << " - Inventory and Sales Management System\n";

        bool running = true;
        while (running && !inputClosed)
        {
            showMenu();

            int choice;
            if (!readInt("Choice: ", choice))
            {
                break; // input ended: leave the loop
            }

            switch (choice)
            {
            case 1: handleAddProduct();        break;
            case 2: handleUpdatePrice();       break;
            case 3: handleUpdateQuantity();    break;
            case 4: handleSearch();            break;
            case 5: handleDisplayAll();        break;
            case 6: handleLowStock();          break;
            case 7: handleProcessPurchase();   break;
            case 8: handleDisplayReceipt();    break;
            case 9:
                std::cout << "Goodbye. Thank you for using the system.\n";
                running = false;
                break;
            default:
                std::cout << "Invalid choice: please enter a number from 1 to 9.\n";
            }
        }

        if (inputClosed)
        {
            std::cout << "\nInput closed. Exiting.\n";
        }
    }
};
