#ifndef INVENTORYCONTROL_H
#define INVENTORYCONTROL_H
#include <string>
using namespace std;

class InventoryControl {
private:
    string productName;
    int stock;
    double price;

public:
    InventoryControl();
    InventoryControl(string name, int s, double p);
    string getProductName();
    int getStock();
    double getPrice();
    void setProductName(string name);
    void setStock(int s);
    void setPrice(double p);
};

#endif