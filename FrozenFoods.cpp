#include "FrozenFoods.h"

FrozenFoods::FrozenFoods(string& n , double p , int s , string& eDate , int defT ) 
            : product( n , p , s) , expiryDate(eDate) , defrostTime(defT){}


void FrozenFoods::display() const{
    product::display();
    cout<<"Expiry Date: "<<expiryDate<<endl;
    cout<<"Defrost Time: "<<defrostTime<<endl;
}

void FrozenFoods::checkfreshness() const{
    cout<<"Checking Frozen Status of "<<name<<endl;
}

void FrozenFoods::getStorageType() const{
    cout<<"Storage Type : Freezer(-18°C)"<<endl;
}

json FrozenFoods::tojson() const{
    json j = product::tojson();

    j["Expiry Date"]= expiryDate;
    j["Defrost Time"]= defrostTime;

    return j;
}

FrozenFoods FrozenFoods::fromjson(json& j){
    string n = j.at("Name").get<string>();
    double p = j.at("Price").get<double>();
    int s=j.at("Stock").get<int>();


    string eDate = j.at("Expiry Date").get<string>();
    int defT = j.at("Defrost Time").get<int>();

    return FrozenFoods(n , p , s , eDate , defT);
}