#ifndef BEVERAGES_H
#define BEVERAGES_H

#include "product.h"

class Beverages : public product{
    private:
    double volume;
    double caffeineContent;
    bool Carbonated;

    public:
    Beverages(string& n , double p , int s , double v , double cContent , bool carb);

    void display() const override;
   
    void isCarbonated() const;

    json tojson() const;

    static Beverages fromjson(json& j);
};

#endif