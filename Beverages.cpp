#include "Beverages.h"

Beverages::Beverages(string& n, double p , int s , double v , double cContent , bool carb )
          : product(n , p , s) ,  volume(v) , caffeineContent(cContent) , Carbonated(carb){}


void Beverages::display() const{
    product::display();
    cout<<"Volume: "<<volume<<endl;
    cout<<"Caffeine Content:"<<caffeineContent<<endl;
}

void Beverages::isCarbonated() const{
    cout<<name<<" is "<<(Carbonated ? "Carbonated" : "Not-Carbonated")<<"..\n"<<endl;
}

json Beverages::tojson() const{
    json j = product::tojson();

    j["Volume"]=volume;
    j["Caffiene Content"]=caffeineContent;
    j["Carbonated"]=Carbonated;

    return j ;
}

Beverages Beverages::fromjson(json& j){
    string n = j.at("Name").get<string>();
    double p = j.at("Price").get<double>();
    int s = j.at("Stock").get<int>();


    double v = j.at("Volume").get<double>();
    double cContent = j.at("Caffiene Content").get<double>();
    bool carb = j.at("Carbonated").get<bool>();

    return Beverages(n , p , s , v , cContent , carb);
}