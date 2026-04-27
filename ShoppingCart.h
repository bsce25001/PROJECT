#ifndef SHOPPINGCART_H
#define SHOPPINGCART_H

#include "Vector.h"
#include "CartItem.h" 
#include <string>
using namespace std;

class ShoppingCart {
private:
    string customerID;
    Vector<CartItem> items; 

public:
    // Constructors
    ShoppingCart();
    ShoppingCart(const string& id);

    // Core Cart Operations
    void addProduct(product* p, int quantity = 1); 
    void removeProduct(const string& productName); 
    void updateQuantity(const string& productName, int newQuantity);

    // Utilities
    void viewItems() const;
    double calculateTotal() const;
    void checkout();

    // Getters
    string getCustomerID() const;
};

#endif