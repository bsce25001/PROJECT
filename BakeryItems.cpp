#include "BakeryItems.h"

BakeryItems::BakeryItems(string& n , double p , int s , string& bakedT, bool GlutenF)
            :product(n , p , s) , bakedTime(bakedT) , isGlutenFree(GlutenF){}


void BakeryItems::display() const{
     product::display();
     cout<<"Baked: "<<bakedTime<<endl;
     cout<<"Gluten-Free: "<<(isGlutenFree ? "Yes." : "No");
}

void BakeryItems::checkfreshness() const{
    cout<<"Checking Freshness of: "<<name<<"(Baked Time: "<<bakedTime<<" )...\n";
}

json BakeryItems::tojson() const{
    json j = product::tojson();

    j["Baked Time"] = bakedTime;
    j["Gluten Free"] = isGlutenFree;

    return j;
}

BakeryItems BakeryItems::fromjson(json& j){
    string n = j.at("Name").get<string>();
    double p = j.at("Price").get<double>();
    int s = j.at("Stock").get<int>();


    string bakedT = j.at("Baked Time").get<string>();
    bool GlutenF = j.at("Gluten Free").get<bool>();

    return BakeryItems(n , p , s , bakedT , GlutenF);
}