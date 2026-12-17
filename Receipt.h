#pragma once

// ============================================================================
//  Receipt.h: Question 3, Discount Calculation and Receipt Generation
//
//  The discount functions and the Receipt class were written by Ocran. When
//  the team's files were combined into one system, these changes were made
//  (each is marked "added" or "changed" below):
//    - the file is now a header with the includes it needs
//    - the discount amount is rounded to two decimal places
//    - the Receipt takes the transaction number as a second argument, because
//      the final Order class has no order number
//    - the Receipt reads the total with Order::getTotal()
//    - the Receipt has two more getters, for the customer name and final amount
//      (used by menu option 8)
// ============================================================================

#include <cmath>    // added: rounding the discount
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Order.h"  // added: the Receipt reads a finished Order and its OrderItem lines

const std::string SHOP_NAME = "Ama's Mini Mart";

// Returns the discount rate for a purchase total: 10% from GHS 200, 5% from GHS 100, otherwise none
double calculateDiscountRate(double total) {
    if (total >= 200.0) {
        return 0.10;
    }
    if (total >= 100.0) {
        return 0.05;
    }
    return 0.0;
}

// Returns the discount amount for a purchase total
// changed: rounded to two decimal places, so the printed amounts always add up
double calculateDiscountAmount(double total) {
    return std::round(total * calculateDiscountRate(total) * 100.0) / 100.0;
}

// Returns the amount the customer pays after the discount
double calculateFinalAmount(double total) {
    return total - calculateDiscountAmount(total);
}

class Receipt {
private:
    std::string shopName_;
    std::string customerName_;
    int transactionNo_;
    std::string dateTime_;
    std::vector<OrderItem> items_;
    double subtotal_;
    double discountRate_;
    double discountAmount_;
    double finalAmount_;

    static std::string getCurrentDateTime() {
        std::time_t now = std::time(nullptr);
        std::tm* localTime = std::localtime(&now);
        char buffer[32];
        if (localTime != nullptr &&
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime) > 0) {
            return std::string(buffer);
        }
        // changed: no invented date when the clock cannot be read
        return "date unavailable";
    }

public:
    // changed: the transaction number is passed in, and the total comes from getTotal()
    Receipt(const Order& order, int transactionNo)
        : shopName_(SHOP_NAME),
          customerName_(order.getCustomerName()),
          transactionNo_(transactionNo),
          dateTime_(getCurrentDateTime()),
          items_(order.getItems()),
          subtotal_(order.getTotal()),
          discountRate_(calculateDiscountRate(subtotal_)),
          discountAmount_(calculateDiscountAmount(subtotal_)),
          finalAmount_(calculateFinalAmount(subtotal_)) {}

    int getTransactionNo() const { return transactionNo_; }
    // added: used by menu option 8
    std::string getCustomerName() const { return customerName_; }
    double getFinalAmount() const { return finalAmount_; }

    // added: builds text such as "GHS 258.00" so the amount lines up as one block
    static std::string moneyText(const std::string& prefix, double amount) {
        std::ostringstream out;
        out << prefix << std::fixed << std::setprecision(2) << amount;
        return out.str();
    }

    // changed: the lines are aligned in columns so the receipt reads like a till slip
    void display() const {
        const std::string line(62, '-');
        std::cout << shopName_ << "\n";
        std::cout << "SALES RECEIPT\n";
        std::cout << "Transaction No: TXN-" << transactionNo_ << '\n';
        std::cout << "Date & Time: " << dateTime_ << '\n';
        std::cout << "Customer Name: " << customerName_ << '\n';
        std::cout << line << '\n';
        std::cout << std::left << std::setw(26) << "Product" << std::right
                  << std::setw(5) << "Qty" << std::setw(17) << "Unit Price (GHS)"
                  << std::setw(14) << "Total (GHS)" << '\n';
        std::cout << line << '\n';

        std::cout << std::fixed << std::setprecision(2);
        for (const OrderItem& item : items_) {
            std::cout << std::left << std::setw(26) << item.getProductName() << std::right
                      << std::setw(5) << item.getQuantity()
                      << std::setw(17) << item.getUnitPrice()
                      << std::setw(14) << item.getSubtotal() << '\n';
        }

        std::cout << line << '\n';
        std::cout << std::left << std::setw(44) << "Subtotal:" << std::right
                  << std::setw(18) << moneyText("GHS ", subtotal_) << '\n';
        std::cout << std::left << std::setw(44)
                  << ("Discount (" + std::to_string(static_cast<int>(discountRate_ * 100)) + "%):")
                  << std::right << std::setw(18) << moneyText("-GHS ", discountAmount_) << '\n';
        std::cout << std::left << std::setw(44) << "FINAL AMOUNT PAYABLE:" << std::right
                  << std::setw(18) << moneyText("GHS ", finalAmount_) << '\n';
        std::cout << line << '\n';
        std::cout << "Thank you for shopping at " << shopName_ << "!\n\n";
    }
};
