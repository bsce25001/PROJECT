#ifndef BAKERYITEMS_H
#define BAKERYITEMS_H

#include "product.h"

class BakeryItems: public product {
    private:
    string bakedTime;
    bool isGlutenFree;

    public:
    BakeryItems(string& n , double p , int s , string& bakedT , bool GlutenF);
    
    void display() const override;
    void checkfreshness() const override;
    void getIngredients() const;

    json tojson() const override;
    static BakeryItems fromjson(json &j);
};

#endif