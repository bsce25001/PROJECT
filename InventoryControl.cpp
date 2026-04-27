#include "InventoryControl.h"

InventoryControl::InventoryControl() {
    productName = "";
    stock = 0;
    price = 0.0;
}
InventoryControl::InventoryControl(string name, int s, double p) {
    productName = name;
    stock = s;
    price = p;
}
string InventoryControl::getProductName() {
    return productName;
}
int InventoryControl::getStock() {
    return stock;
}
double InventoryControl::getPrice() {
    return price;
}
void InventoryControl::setProductName(string name) {
    productName = name;
}
void InventoryControl::setStock(int s) {
    stock = s;
}
void InventoryControl::setPrice(double p) {
    price = p;
}