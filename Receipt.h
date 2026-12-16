#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include "Order.h"
#include "Discount.h"

const std::string SHOP_NAME = "Ama's Mini Mart";

// Receipt (Question 3 d)
// Takes a snapshot of a finished order, works out the discount and
// final amount once, and can then print itself any number of times.
class Receipt
{
private:
    std::string shopName;
    std::string customerName;
    int transactionNo{0};
    std::string dateTime;
    std::vector<OrderItem> items;
    double subtotal{0.0};
    double discountRate{0.0};   // fraction, e.g. 0.10
    double discountAmount{0.0};
    double finalAmount{0.0};

    // Current local date and time as text, e.g. "2026-12-05 07:30"
    static std::string currentDateTime()
    {
        std::time_t now = std::time(nullptr);
        std::tm *localTime = std::localtime(&now);
        char buffer[32];

        // localtime() can fail and return nullptr, so check before using it
        // (safety check taken from Ocran's Start.cpp)
        if (localTime != nullptr &&
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localTime) > 0)
        {
            return buffer;
        }
        return "date unavailable";
    }

public:
    // Builds the receipt from an order and a transaction number
    Receipt(const Order &order, int number)
    {
        shopName = SHOP_NAME;
        customerName = order.getCustomerName();
        transactionNo = number;
        dateTime = currentDateTime();
        items = order.getItems();

        subtotal = order.getTotal();
        discountRate = Discount::getRate(subtotal);
        discountAmount = Discount::getAmount(subtotal);
        finalAmount = Discount::getFinalAmount(subtotal);
    }

    // Getters
    int getTransactionNo() const { return transactionNo; }
    std::string getCustomerName() const { return customerName; }
    double getSubtotal() const { return subtotal; }
    double getDiscountAmount() const { return discountAmount; }
    double getFinalAmount() const { return finalAmount; }

    // Print the full receipt
    void display() const
    {
        const int width = 74;

        std::cout << '\n'
                  << std::string(width, '=') << '\n'
                  << std::right
                  << std::setw((width + static_cast<int>(shopName.size())) / 2) << shopName << '\n'
                  << std::string(width, '=') << '\n';
        std::cout << "Customer       : " << customerName << '\n'
                  << "Transaction No : " << transactionNo << '\n'
                  << "Date           : " << dateTime << '\n'
                  << "(amounts in GHS)\n"
                  << std::string(width, '-') << '\n';

        std::cout << std::left
                  << std::setw(12) << "Product ID"
                  << std::setw(22) << "Product Name"
                  << std::right
                  << std::setw(10) << "Qty"
                  << std::setw(16) << "Unit Price"
                  << std::setw(14) << "Item Total"
                  << '\n'
                  << std::string(width, '-') << '\n';

        for (size_t i = 0; i < items.size(); i++)
        {
            items[i].displayRow();
        }

        std::cout << std::string(width, '-') << '\n'
                  << std::fixed << std::setprecision(2)
                  << std::left << std::setw(60) << "Subtotal"
                  << std::right << std::setw(14) << subtotal << '\n';

        std::cout << std::left << std::setw(60)
                  << ("Discount (" + formatPercent(discountRate) + ")")
                  << std::right << std::setw(14) << discountAmount << '\n';

        std::cout << std::string(width, '=') << '\n'
                  << std::left << std::setw(60) << "FINAL AMOUNT PAYABLE"
                  << std::right << std::setw(14) << finalAmount << '\n'
                  << std::string(width, '=') << '\n'
                  << std::right << std::setw((width + 31) / 2) << "Thank you for shopping with us!" << '\n';
    }

private:
    // 0.10 becomes "10%", 0.05 becomes "5%", 0.0 becomes "0%"
    static std::string formatPercent(double rate)
    {
        return std::to_string(static_cast<int>(std::round(rate * 100.0))) + "%";
    }
};
