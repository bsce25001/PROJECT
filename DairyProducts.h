#ifndef DAIRYPRODUCTS_H
#define DAIRYPRODUCTS_H

#include "product.h"
#include <iostream>
#include <string>
using namespace std;

class dairyProducts : public product {
    private:
    string expiryDate;
    double storageTemperature;

    public:
    dairyProducts(const string& n ,double p , int s ,
                 string& exp , double temp);

    void display() const override;
    void checkfreshness() const override;

    json tojson() const override;
    static dairyProducts fromjson(const json& j);

};


#endif