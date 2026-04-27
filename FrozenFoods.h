#ifndef FROZENFOODS_H
#define FROZENFOODS_H

#include "product.h"


class FrozenFoods: public product{
    private:
    string expiryDate;
    int defrostTime;

    public:
    FrozenFoods(string& n , double p , int s , string& eDate , int defT );

    void display() const override;
    void checkfreshness() const override;
    void getStorageType() const;

    json tojson() const override;
    static FrozenFoods fromjson(json& j);


};
#endif