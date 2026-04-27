#include "ProductManager.h"
#include <iostream>


using namespace std;

// Initialize the static instance pointer to null
ProductManager* ProductManager::instance = nullptr;

// Private Constructor
ProductManager::ProductManager() {
    catalog = new ProductCatalog();
}

// Destructor to clean up heap objects
ProductManager::~ProductManager() {
    delete catalog;
}

// Singleton Accessor
ProductManager* ProductManager::getInstance() {
    if (instance == nullptr) {
        instance = new ProductManager(); // Lazy evaluation
    }
    return instance;
}

// Memory clean up for global pointer
void ProductManager::destroyInstance() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

ProductCatalog* ProductManager::getCatalog() const {
    return catalog;
}

// The Core Operations Loop
void ProductManager::start() {
    // 1. Create your new menu object
    MenuSystem menu;
    
    // 2. Hand over complete control to the menu loop!
    menu.run(); 
}



