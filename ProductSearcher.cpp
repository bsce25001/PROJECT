#include "ProductSearcher.h"

//  search by Name
product* ProductSearcher::searchByName(const std::string& name, ProductCatalog* catalog) {
    Vector<product*>& prods = catalog->getProducts();
    for (int i = 0; i < prods.getSize(); ++i) {
        if (prods.get(i)->getname() == name) {
            return prods.get(i);
        }
    }
    return nullptr;
}

// search by Price Range
Vector<product*> ProductSearcher::searchByPriceRange(double min, double max, ProductCatalog* catalog) {
    Vector<product*> results;
    Vector<product*>& prods = catalog->getProducts();
    
    for (int i = 0; i < prods.getSize(); ++i) {
        double price = prods.get(i)->getprice();
        if (price >= min && price <= max) {
            results.push_back(prods.get(i));
        }
    }
    return results;
}

// search by Attribute (Uses JSON  dynamically).
Vector<product*> ProductSearcher::searchByAttribute(const std::string& key, const std::string& value, ProductCatalog* catalog) {
    Vector<product*> results;
    Vector<product*>& prods = catalog->getProducts();
    
    for (int i = 0; i < prods.getSize(); ++i) {
        // Convert product to JSON to check hidden derived variables
        json j = prods.get(i)->tojson(); 
        
        // Check if the key exists and matches the target value
        if (j.contains(key) && j.at(key).get<std::string>() == value) {
            results.push_back(prods.get(i));
        }
    }
    return results;
}

// search for Low Stock Items
Vector<product*> ProductSearcher::searchLowStock(int threshold, ProductCatalog* catalog) {
    Vector<product*> results;
    Vector<product*>& prods = catalog->getProducts();
    
    for (int i = 0; i < prods.getSize(); ++i) {
        if (prods.get(i)->getstock() < threshold) {
            results.push_back(prods.get(i));
        }
    }
    return results;
}