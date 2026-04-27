#ifndef CARTITEM_H
#define CARTITEM_H

#include "product.h"

class CartItem {
private:
    product* productPtr; // Points to the actual product in my catalog
    int quantity;        
public:
    // Constructors
    CartItem();
    CartItem(product* p, int qty);
    ~CartItem();

    // Getters
    product* getProduct() const;
    int getQuantity() const;
    double getTotalPrice() const; 

    // Setters
    void setQuantity(int qty);

    // Utilities
    void displayCartItem() const;
    bool operator==(const CartItem& other) const;
};

#endif