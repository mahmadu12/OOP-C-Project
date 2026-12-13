# Ama's Mini Mart: Mini Shop Inventory and Sales Management System

End-of-semester group project for **Object-Oriented Programming with C++**
(Academic City University). A menu-driven console application that helps Ama,
the owner of a small provision shop, manage her products, monitor stock,
process customer purchases, calculate bills with discounts and print receipts.

## Features

| Menu option | Description | Status |
|---|---|---|
| 1. Add New Product | Adds a product with an auto-generated unique ID; rejects empty names and negative price/quantity | Done |
| 2. Update Product Price | Changes the price of an existing product; rejects negatives | Done |
| 3. Update Product Quantity | Changes the stock of an existing product; rejects negatives | Done |
| 4. Search for Product | Looks up a product by ID | Done |
| 5. Display All Products | Prints the inventory as a table | Done |
| 6. Display Low-Stock Products | Lists products with 5 or fewer units | Done |
| 7. Process Customer Purchase | Builds an order, checks stock, reduces stock after a successful sale | Done |
| 8. Display Sales Receipt | Lists every sale and shows any receipt with its discount and final amount | Done |
| 9. Exit | Quits the program | Done |

Discount policy: below GH₵100 gets no discount, GH₵100 to GH₵199.99 gets 5%,
and GH₵200 and above gets 10%.

## Class design

| Class | Responsibility |
|---|---|
| `Product` | Holds one product's ID, name, unit price and quantity as private data, with validated setters and getters |
| `Inventory` | Owns the collection of products; add, update, search, display and low-stock operations; loads the sample data |
| `OrderItem` | One line of a purchase: a product snapshot plus the quantity bought, and its subtotal |
| `Order` | One customer's purchase: a list of `OrderItem` objects, the total, and the stock check before checkout |
| `Receipt` | Builds and prints the receipt: items, subtotal, discount percentage and amount, final amount |

## OOP concepts demonstrated

- **Encapsulation**: all `Product` attributes are private; they change only through setters such as `setPrice()` and `setQuantity()`, which reject negative values.
- **Constructors and constructor delegation**: `Product` has a full constructor, a default constructor and an ID-and-name constructor that delegate to one another.
- **Composition**: an `Order` contains many `OrderItem` objects.
- **Separation of concerns**: the menu code only talks to the classes; it contains no business rules.

## Project structure

```
OOP-C-Project/
├── Product.h         # Product class (Q1)
├── Inventory.h       # Inventory class (Q1)
├── OrderItem.h       # OrderItem class (Q2)
├── Order.h           # Order class: totals, stock check, completeSale (Q2)
├── Discount.h        # Discount policy (Q3)
├── Receipt.h         # Receipt class (Q3)
├── ShopApp.h         # Menu-driven application class (Q4)
├── test_main.cpp     # main(): creates a ShopApp and runs it
├── receipt_demo.cpp  # Kofi's purchase demo (Q3 e)
├── tests/            # small test programs for Product, Inventory and Order
├── make_single_file.sh  # joins everything into one AmasMiniMart.cpp for submission
├── lab_brief.txt     # Text copy of the project brief
└── README.md
```

## Build and run

Requires a C++17 compiler (g++ or clang++).

```bash
g++ -std=c++17 -Wall -Wextra test_main.cpp -o shop
./shop
```

The small test programs are built from the project folder, for example:

```bash
g++ -std=c++17 -I . tests/test_order.cpp -o test_order && ./test_order
```

For submission, `bash make_single_file.sh` creates the single file `AmasMiniMart.cpp`.

On Windows use `shop.exe` instead of `./shop`.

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

## Demo: Kofi's purchase

| ID | Item | Qty | Unit price | Total |
|---|---|---|---|---|
| P001 | Rice (5kg) | 1 | 120.00 | 120.00 |
| P002 | Cooking Oil (1L) | 2 | 45.00 | 90.00 |
| P005 | Biscuit | 3 | 8.00 | 24.00 |
| P006 | Soft Drink | 2 | 12.00 | 24.00 |

Subtotal GH₵258.00, discount 10% (GH₵25.80), **final amount GH₵232.20**.
Stock afterwards: Rice 14, Cooking Oil 6, Biscuit 27, Soft Drink 2.

## Team workflow

```bash
git pull origin main        # get the latest changes before you start
git add <files>
git commit -m "Short description of the change"
git push origin main
```

Pull before every working session, and commit source files only, not compiled binaries.

## Authors

- Mohammed (`mahmadu12`)
- Honoré (`honore-nduwayo`)
- Andrey
- Ocran

Lecturer: Yawson Emmanuel Nketsia. Faculty Assistant: Akua Nkrumah.
