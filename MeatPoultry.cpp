#include "MeatPoultry.h"


MeatPoultry::MeatPoultry(string& n , double p , int s , string& c , double w )
            : product( n , p , s) , cut(c) , weight(w){}


void MeatPoultry::display() const{
    product::display();
    cout<<"Cut: "<<cut<<endl;
    cout<<"Weight: "<<weight<<" kg"<<endl;
}

void MeatPoultry::checkfreshness() const{
    cout<<"Checking Freshness of "<<name<<"(Cut "<< cut <<" )...\n";
}

void MeatPoultry::getOrigin() const{
    cout<<"Origin : Local Farm/ Imported";
}

json MeatPoultry::tojson() const{
    json j = product::tojson();

    j["Cut"]=cut;
    j["Weight"]=weight;

    return j;

}

MeatPoultry MeatPoultry::fromjson(json& j){
   
    string n = j.at("Name").get<string>();
    double p = j.at("Price").get<double>();
    int s = j.at("Stock").get<int>();


    string c = j.at("Cut").get<string>();
    double w = j.at("Weight").get<double>();

    return MeatPoultry(n , p , s , c , w);
}