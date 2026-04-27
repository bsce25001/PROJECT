#ifndef DRYPANTRYGOODS_H
#define DRYPANTRYGOODS_H

#include "product.h"

class DryPantryGoods : public product {
    private:
    string packageSize;
    int cookingTime;

    public:
    DryPantryGoods(string& n , double p , int s , string& pSize , int cTime);

    void display() const override;
    void checkfreshness() const override;
    void viewNutrition() const;

    json tojson() const override;
    static DryPantryGoods fromjson(json& j);
};

#endif