#include "CartItem.h"
#include <iostream>

using namespace std;

CartItem::CartItem() : productPtr(nullptr), quantity(0) {}

CartItem::CartItem(product* p, int qty) : productPtr(p), quantity(qty) {}

CartItem::~CartItem() {}

product* CartItem::getProduct() const {
    return productPtr;
}

int CartItem::getQuantity() const {
    return quantity;
}

// Automatically calculates based on the original product price
double CartItem::getTotalPrice() const {
    if (productPtr != nullptr) {
        return productPtr->getprice() * quantity;
    }
    return 0.0;
}

void CartItem::setQuantity(int qty) {
    quantity = qty;
}

void CartItem::displayCartItem() const {
    if (productPtr != nullptr) {
        cout << "Item: " << productPtr->getname() 
             << " | Price: $" << productPtr->getprice() 
             << " | Qty: " << quantity 
             << " | Subtotal: $" << getTotalPrice() << endl;
    }
}

// Equality operator checks if they point to the exact same product
bool CartItem::operator==(const CartItem& other) const {
    return productPtr == other.productPtr;
}