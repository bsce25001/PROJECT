#include "DairyProducts.h"

dairyProducts::dairyProducts(const string& n , double p , int s 
                            , string& exp , double temp) 
                : product( n , p , s) , expiryDate(exp) , storageTemperature(temp){}


void dairyProducts::display() const{
    product::display();
    cout<<"Expiry date : " << expiryDate <<endl;
    cout<<"Temperature: "<<storageTemperature<<"°C"<<endl;
}

void dairyProducts::checkfreshness() const{
    cout<<"Checking Freshness of dairy product...\n";
}

json dairyProducts::tojson() const{
        json j = product::tojson();

        j["Expiry Date"]=expiryDate;
        j["Storage Temperature"]=storageTemperature;

        return j;
}

dairyProducts dairyProducts::fromjson(const json& j){
       string n = j.at("Name").get<string>();
       double p = j.at("Price").get<double>();
       int s = j.at("Stock").get<int>();

       string exp = j.at("Expiry Date").get<string>();
       double temp = j.at("Storage Temperature").get<double>();

       return dairyProducts(n , p ,s , exp , temp);
       

}