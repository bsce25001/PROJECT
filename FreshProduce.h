#ifndef FRESHPRODUCE_H
#define FRESHPRODUCE_H

#include "product.h"

class freshProduce : public product{
    private:
      string type;
      string harvestDate;

    public:
    freshProduce(string& n , double p , int s , string& typ , string& hD );

    void display() const override;
    void checkfreshness() const override;

    void isOrganic() const;

    json tojson() const override;
    static freshProduce fromjson(json &j);

};
#endif