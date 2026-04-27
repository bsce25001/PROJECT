#include "FreshProduce.h"

freshProduce::freshProduce(string& n , double p , int s , string& typ , string& hD) 
            :product(n , p , s) , type(typ) , harvestDate(hD){}

void freshProduce::display() const{
    product::display();
    cout<<"Type: "<<type<<endl;
    cout<<"Harvest Date: "<<harvestDate<<endl;
}

void freshProduce::checkfreshness() const{
    cout<<"Freshness of type: "<<type<<"(Harvested : "<<harvestDate<<" )...\n";
}

void freshProduce::isOrganic() const{
    cout<<"This Fresh Produce object is: "<<(type=="Organic" ? "Organic" : "Non-Organic")<<"..\n";
}

json freshProduce::tojson() const{
        json j = product::tojson();

        j["type"]=type;
        j["Harvest Date"]=harvestDate;

        return j;
}

freshProduce freshProduce::fromjson(json& j){
       string n = j.at("Name").get<string>();
       double p = j.at("Price").get<double>();
       int s = j.at("Stock").get<int>();


       string typ = j.at("type").get<string>();
       string hD = j.at("Harvest Date").get<string>();

       return freshProduce(n , p , s , typ , hD);
}