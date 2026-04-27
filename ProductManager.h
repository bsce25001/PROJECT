#ifndef PRODUCTMANAGER_H
#define PRODUCTMANAGER_H


#include "ProductCatalog.h"
#include "MenuSystem.h"
#include <string>
using namespace std;


class ProductManager{
private:
    static ProductManager* instance;
    ProductCatalog* catalog;

    // Private constructor (Singleton)
    ProductManager(); 

public:
    // Destructor to clean up catalog memory
    ~ProductManager();

    // Singleton access
    static ProductManager* getInstance();
    
    // Delete instance to prevent memory leaks
    static void destroyInstance();

    // Core execution loop
    void start(); 

    // Getter for catalog
    ProductCatalog* getCatalog() const;
};

#endif