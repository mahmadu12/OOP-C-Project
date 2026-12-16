# Ama's Mini Mart: Mini Shop Inventory and Sales Management System

End-of-semester group project for Object-Oriented Programming with C++ at Academic City University. It is a menu-driven console program for Ama, who owns a small provision shop. She can manage products, watch stock levels, process customer purchases, apply discounts and print receipts.

## Features

| Menu option | What it does |
|---|---|
| 1. Add New Product | Adds a product with an automatically generated unique ID. Empty names and negative prices or quantities are rejected. |
| 2. Update Product Price | Changes the price of an existing product. Negative prices are rejected. |
| 3. Update Product Quantity | Changes the stock of an existing product. Negative quantities are rejected. |
| 4. Search for Product | Looks up a product by ID. |
| 5. Display All Products | Prints the whole inventory as a table. |
| 6. Display Low-Stock Products | Lists products with 5 or fewer units. |
| 7. Process Customer Purchase | Builds an order, checks stock, and reduces stock only after a successful sale. |
| 8. Display Sales Receipt | Lists every sale and shows any receipt with its discount and final amount. |
| 9. Exit | Quits the program. |

Discount policy: a total below GH₵100 gets no discount, GH₵100 to GH₵199.99 gets 5%, and GH₵200 or more gets 10%.

## Classes

| Class | Responsibility |
|---|---|
| `Product` | Holds one product's ID, name, unit price and quantity as private data, with validated setters and getters. |
| `Inventory` | Owns the collection of products and handles add, update, search, display and low-stock checks. Starts with the sample data. |
| `OrderItem` | One line of a purchase: a product snapshot, the quantity bought and the subtotal. |
| `Order` | One customer's purchase: a list of `OrderItem` objects, the total, and the stock check before checkout. |
| `Discount` | The discount policy, with static functions for the rate, the discount amount and the final amount. |
| `Receipt` | Builds and prints the receipt: items, subtotal, discount percentage and amount, and the final amount. |
| `ShopSystem` | The menu-driven program class. It owns the inventory and the receipts, shows the menu, checks every input and runs each option, so `main()` stays tiny. |

## OOP concepts used

- Encapsulation: every `Product` attribute is private and changes only through setters such as `setPrice()` and `setQuantity()`, which reject negative values.
- Constructors and constructor delegation: `Product` has a full constructor, a default constructor and an ID-and-name constructor that delegate to one another.
- Composition: an `Order` contains many `OrderItem` objects.
- Separation of concerns: the menu code talks to the classes and holds no business rules.

## Files

```
OOP-C-Project/
├── Product.h        Product class (Q1)
├── Inventory.h      Inventory class (Q1)
├── OrderItem.h      OrderItem class (Q2)
├── Order.h          Order class: totals, stock check, completeSale (Q2)
├── Discount.h       Discount policy (Q3)
├── Receipt.h        Receipt class (Q3)
├── shop_system.h    Menu-driven program class (Q4)
├── test_main.cpp    main(): creates a ShopSystem and runs it
└── README.md
```

## Build and run

You need a C++17 compiler (g++ or clang++).

```bash
g++ -std=c++17 -Wall -Wextra test_main.cpp -o shop
./shop
```

On Windows, run `shop.exe` instead of `./shop`.

You only compile `test_main.cpp`. It includes `shop_system.h`, which pulls in all the other headers.

## Sample data

| ID | Product | Unit price (GH₵) | Quantity |
|---|---|---|---|
| P001 | Rice (5kg) | 120.00 | 15 |
| P002 | Cooking Oil (1L) | 45.00 | 8 |
| P003 | Sugar (1kg) | 18.00 | 20 |
| P004 | Milk (Tin) | 25.00 | 5 |
| P005 | Biscuit | 8.00 | 30 |
| P006 | Soft Drink | 12.00 | 4 |
| P007 | Sardine | 15.00 | 12 |
| P008 | Tomato Paste | 10.00 | 18 |

## Example: Kofi's purchase

| ID | Item | Qty | Unit price | Total |
|---|---|---|---|---|
| P001 | Rice (5kg) | 1 | 120.00 | 120.00 |
| P002 | Cooking Oil (1L) | 2 | 45.00 | 90.00 |
| P005 | Biscuit | 3 | 8.00 | 24.00 |
| P006 | Soft Drink | 2 | 12.00 | 24.00 |

The subtotal is GH₵258.00. The 10% discount is GH₵25.80, so the final amount is GH₵232.20. Afterwards the stock is Rice 14, Cooking Oil 6, Biscuit 27 and Soft Drink 2.

## Team

Group 2:

- Honoré Nduwayo (10012500060), GitHub `honore-nduwayo`
- Muhammadu Ahmadu (10012500013), GitHub `mahmadu12`
- Elijah Nhyira Ennin (10022500105)
- Nhyira Albert Ocran (10022500191)
- Andrey Obese Yeboah (10012500009)

Lecturer: Yawson Emmanuel Nketsia. Faculty Assistant: Akua Nkrumah.
