#include "DryPantryGoods.h"

DryPantryGoods::DryPantryGoods(string& n , double p , int s , string& pSize , int cTime)
                : product(n , p , s) , packageSize(pSize) , cookingTime(cTime){}


void DryPantryGoods::display() const{
    product::display();
    cout<<"Package Size: "<<packageSize<<endl;
    cout<<"Cooking Time: "<<cookingTime<<endl;
}

void DryPantryGoods::checkfreshness() const{
    cout<<"Checking Freshness of"<<name<<"...\n";
}

void DryPantryGoods::viewNutrition() const{
    cout<<"Nutrition Info: High in Protein, Carbohydrates, etc.\n";
}

json DryPantryGoods::tojson() const{
    json j = product::tojson();

    j["Package Size"]=packageSize;
    j["Cooking Time"]=cookingTime;

    return j;
}

DryPantryGoods DryPantryGoods::fromjson(json& j){
    string n = j.at("Name").get<string>();
    double p = j.at("Price").get<double>();
    int s= j.at("Stock").get<int>();

    string pSize = j.at("Package Size").get<string>();
    int cTime = j.at("Cooking Time").get<int>();

    return DryPantryGoods(n ,p , s , pSize , cTime);

}