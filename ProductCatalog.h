#ifndef PRODUCTCATALOG_H
#define PRODUCTCATALOG_H

#include "product.h"
#include "Vector.h"

class ProductCatalog{
    private:
        Vector<product*> products;
    
    public:
    void addProduct(product* p);
    void displayAll() const;
    Vector<product*>& getProducts();

    product* findProduct(const string& name) const;
    bool removeProduct(const string& name);
    bool updateStock(const string& name , int newStock);
};

#endif