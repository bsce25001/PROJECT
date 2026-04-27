#ifndef PRODUCTSEARCHER_H
#define PRODUCTSEARCHER_H

#include "ProductCatalog.h"
#include <string>
using namespace std;

class ProductSearcher {
public:
    // static for direct utility access
    static product* searchByName(const string& name, ProductCatalog* catalog);
    
    static Vector<product*> searchByCategory(const string& cat, ProductCatalog* catalog);
    
    static Vector<product*> searchByPriceRange(double min, double max, ProductCatalog* catalog);
    
    static Vector<product*> searchByAttribute(const string& key, const string& value, ProductCatalog* catalog);

    static Vector<product*> searchLowStock(int threshold, ProductCatalog* catalog);
};

#endif