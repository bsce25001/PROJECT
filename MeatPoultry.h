#ifndef MEATPOULTRY_H
#define MEATPOULTRY_H
#include "product.h"

class MeatPoultry: public product{
    private :
    string cut;
    double weight;
    
    public:
    MeatPoultry(string& n , double p , int s , string& c , double w);

    void display() const override ;
    void checkfreshness() const override;

    void getOrigin() const;

    json tojson() const override;
    static MeatPoultry fromjson(json &j);

};


#endif