#pragma once
#include <cmath>

// Discount policy for Ama's Mini Mart (Question 3 a, b, c)
//   Below GHS 100          : no discount
//   GHS 100 to GHS 199.99  : 5%
//   GHS 200 and above      : 10%
//
// All members are static, so the policy is used without creating an object:
//   Discount::getRate(258.00) returns 0.10
class Discount
{
private:
    // Round to 2 decimal places so printed amounts always add up
    static double roundToCents(double amount)
    {
        return std::round(amount * 100.0) / 100.0;
    }

public:
    // Discount rate as a fraction (0.05 means 5%)
    static double getRate(double total)
    {
        if (total >= 200.0)
        {
            return 0.10;
        }
        if (total >= 100.0)
        {
            return 0.05;
        }
        return 0.0;
    }

    // Discount amount in cedis
    static double getAmount(double total)
    {
        if (total <= 0)
        {
            return 0.0;
        }
        return roundToCents(total * getRate(total));
    }

    // Amount the customer actually pays after the discount
    static double getFinalAmount(double total)
    {
        if (total <= 0)
        {
            return 0.0;
        }
        return roundToCents(total - getAmount(total));
    }
};
