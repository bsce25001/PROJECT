#include "MenuSystem.h"
#include "ProductSearcher.h"
#include <iostream>

using namespace std;

void MenuSystem::run() {
    int choice = 0;
    while (true) {
        showMainMenu();
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: handleCatalogOperations(); break;
            case 2: handleCartOperations(); break;
            case 3: 
                cout << "Logging out of the system..." << endl;
                return; // Exits loop and saves file in ProductManager
            default: cout << "Invalid choice!" << endl;
        }
    }
}

void MenuSystem::showMainMenu() const {
    cout << "\n==== MAIN SYSTEM MENU ====" << endl;
    cout << "1. Catalog Management" << endl;
    cout << "2. My Shopping Cart" << endl;
    cout << "3. Exit System" << endl;
    cout << "==========================" << endl;
}

void MenuSystem::showCatalogMenu() const {
    cout << "\n---- CATALOG OPERATIONS ----" << endl;
    cout << "1. Display All Products" << endl;
    cout << "2. Search Product" << endl;
    cout << "3. Back to Main Menu" << endl;
    cout << "----------------------------" << endl;
}

void MenuSystem::handleCatalogOperations() {
    ProductCatalog* catalog = ProductManager::getInstance()->getCatalog();
    int choice = 0;
    
    showCatalogMenu();
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        catalog->displayAll();
    } else if (choice == 2) {
        handleSearch();
    }
}

void MenuSystem::showCartMenu() const {
    cout << "\n---- CART OPERATIONS ----" << endl;
    cout << "1. View My Cart" << endl;
    cout << "2. Add Item to Cart" << endl;
    cout << "3. Checkout" << endl;
    cout << "4. Back to Main Menu" << endl;
    cout << "-------------------------" << endl;
}

void MenuSystem::handleCartOperations() {
    ProductCatalog* catalog = ProductManager::getInstance()->getCatalog();
    int choice = 0;
    
    showCartMenu();
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        cart.viewItems();
    } else if (choice == 2) {
        string name;
        cout << "Enter product name to add: ";
        getline(cin, name);
        
        product* p = catalog->findProduct(name);
        if (p != nullptr) {
            cart.addProduct(p, 1);
        } else {
            cout << "Product not found in store!" << endl;
        }
    } else if (choice == 3) {
        cart.checkout();
    }
}

void MenuSystem::handleSearch() {
    string name;
    cout << "Enter name to search: ";
    getline(cin, name);
    
    product* p = ProductSearcher::searchByName(name, ProductManager::getInstance()->getCatalog());
    if (p != nullptr) {
        p->display();
    } else {
        cout << "Not found!" << endl;
    }
}