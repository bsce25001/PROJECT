#include "ShoppingCart.h"
#include <iostream>

using namespace std;

ShoppingCart::ShoppingCart() : customerID("Guest") {}

ShoppingCart::ShoppingCart(const string& id) : customerID(id) {}

void ShoppingCart::addProduct(product* p, int quantity) {
    if (p == nullptr) return;

    // Check if the product is already in the cart
    for (int i = 0; i < items.getSize(); ++i) {
        if (items.get(i).getProduct()->getname() == p->getname()) {
            int currentQty = items.get(i).getQuantity();
            items.get(i).setQuantity(currentQty + quantity);
            cout << "Updated quantity of " << p->getname() << " in cart.\n";
            return;
        }
    }

    // If it's a new product, add a new CartItem
    items.push_back(CartItem(p, quantity));
    cout << p->getname() << " added to cart.\n";
}

void ShoppingCart::removeProduct(const string& productName) {
    for (int i = 0; i < items.getSize(); ++i) {
        if (items.get(i).getProduct()->getname() == productName) {
            items.remove(items.get(i));
            cout << productName << " removed from cart.\n";
            return;
        }
    }
    cout << productName << " was not found in the cart.\n";
}

// Updates quantity directly
void ShoppingCart::updateQuantity(const string& productName, int newQuantity) {
    if (newQuantity <= 0) {
        removeProduct(productName);
        return;
    }

    for (int i = 0; i < items.getSize(); ++i) {
        if (items.get(i).getProduct()->getname() == productName) {
            items.get(i).setQuantity(newQuantity);
            cout << "Quantity updated for " << productName << ".\n";
            return;
        }
    }
    cout << productName << " was not found in the cart.\n";
}

void ShoppingCart::viewItems() const {
    cout << "\n===== SHOPPING CART (" << customerID << ") =====" << endl;
    if (items.isEmpty()) {
        cout << "Your cart is empty!" << endl;
        return;
    }

    for (int i = 0; i < items.getSize(); ++i) {
        items.get(i).displayCartItem();
    }
    cout << "--------------------------------------" << endl;
    cout << "Total Bill: $" << calculateTotal() << endl;
    cout << "======================================\n" << endl;
}

double ShoppingCart::calculateTotal() const {
    double total = 0.0;
    for (int i = 0; i < items.getSize(); ++i) {
        total += items.get(i).getTotalPrice();
    }
    return total;
}

void ShoppingCart::checkout() {
    if (items.isEmpty()) {
        cout << "Cannot checkout. Cart is empty!" << endl;
        return;
    }

    cout << "Processing checkout for " << customerID << "..." << endl;
    cout << "Final Total: $" << calculateTotal() << endl;
    cout << "Payment successful. Thank you for shopping with us!" << endl;

    // Clear the cart by keeping removal active until empty
    while (!items.isEmpty()) {
        items.remove(items.get(0));
    }
}

string ShoppingCart::getCustomerID() const {
    return customerID;
}