#ifndef MENUSYSTEM_H
#define MENUSYSTEM_H

#include "ProductManager.h"
#include "ShoppingCart.h"

class MenuSystem {
private:
    ShoppingCart cart; // Gives the user their own active cart
    
    // UI Screens
    void showMainMenu() const;
    void showCatalogMenu() const;
    void showCartMenu() const;

    // Logic Handlers
    void handleCatalogOperations();
    void handleCartOperations();
    void handleSearch();

public:
    void run(); // Fires the loop
};

#endif