#pragma once 
#include <iostream>
#include <string>
#include <vector>
#include "OrderItem.h"

class Order{

    private:
        std::string orderID;
        std::string customerName;
        std::vector<OrderItem> items;


};