#!/bin/bash
# ============================================================================
#  make_single_file.sh
#
#  The project brief asks for ONE complete .cpp file. During development the
#  code lives in several header files so that teammates can work on different
#  classes without editing the same file.
#
#  This script joins them into a single file, AmasMiniMart.cpp, in the right
#  order (a class must appear before the code that uses it):
#
#      Product -> Inventory -> OrderItem -> Order -> Discount -> Receipt
#              -> ShopApp -> main()
#
#  Run it from the project folder, AFTER all teammates' changes are pulled:
#      bash make_single_file.sh
#  Then build and run the result:
#      g++ -std=c++17 -Wall -Wextra AmasMiniMart.cpp -o amas_mini_mart
#      ./amas_mini_mart
#
#  AmasMiniMart.cpp is generated. Do not edit it by hand: change the headers
#  and run this script again.
# ============================================================================

OUTPUT="AmasMiniMart.cpp"
FILES="Product.h Inventory.h OrderItem.h Order.h Discount.h Receipt.h ShopApp.h test_main.cpp"

# Stop with a clear message if a source file is missing
for f in $FILES; do
    if [ ! -f "$f" ]; then
        echo "Missing file: $f (run this script inside the project folder)"
        exit 1
    fi
done

{
    echo "// ============================================================================"
    echo "//  Ama's Mini Mart - Mini Shop Inventory and Sales Management System"
    echo "//  Object-Oriented Programming with C++ - End-of-Semester Project"
    echo "//"
    echo "//  Single-file version generated from the project's header files."
    echo "//  Build:  g++ -std=c++17 -Wall -Wextra AmasMiniMart.cpp -o amas_mini_mart"
    echo "// ============================================================================"
    echo ""

    for f in $FILES; do
        echo ""
        echo "// ---------------------------------------------------------------------------"
        echo "// From: $f"
        echo "// ---------------------------------------------------------------------------"
        # Remove "#pragma once" and the project's own #include "..." lines,
        # because everything is now in this one file.
        grep -v '^#pragma once' "$f" | grep -v '^#include "'
        echo ""
    done
} > "$OUTPUT"

echo "Created $OUTPUT ($(wc -l < "$OUTPUT") lines)"
