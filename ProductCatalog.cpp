#include "ProductCatalog.h"

void ProductCatalog::addProduct(product* p){
    products.push_back(p);
}

void ProductCatalog::displayAll() const {
    for (int i = 0; i < products.getSize(); ++i) {
        products.get(i)->display();
        cout << "----------------------" << endl;
    }
}

Vector<product*>& ProductCatalog::getProducts() {
    return products;
}

product* ProductCatalog::findProduct(const string& name) const {
    for (int i = 0; i < products.getSize(); ++i) {
        if (products.get(i)->getname() == name) {
            return products.get(i); // Found it!
        }
    }
    return nullptr; // Not in the catalog
}

bool ProductCatalog::removeProduct(const string& name) {
    product* p = findProduct(name);
    if (p != nullptr) {
        products.remove(p);
        delete p; // Free the heap memory since it's a pointer!
        return true;
    }
    return false;
}

bool ProductCatalog::updateStock(const string& name, int newStock) {
    product* p = findProduct(name);
    if (p != nullptr) {
        p->setstock(newStock);
        return true;
    }
    return false;
}