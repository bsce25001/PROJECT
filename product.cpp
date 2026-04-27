#include "product.h"

product::product(string name ,double price , int stock )
            : name(name) , price(price) , stock(stock){}

product::product(const product &other)
            : name(other.name) , price(other.price) , stock(other.stock){}

product::~product(){}

void product::checkfreshness() const {
  
}

string product::getname() const{ 
    return name;
}

double product::getprice() const{
    return price;
}

int product::getstock() const{
    return stock;
}

void product::setname(string n){
    name = n;
}

void product::setprice(double p){
    price = p ;
}

void product::setstock(int s){
    stock = s;
}

void product::display() const{
    cout<<"Product name: " << name <<endl ;
    cout<<"Product price: " << price <<endl;
    cout<<"Stock: " <<stock <<endl;
}

int product::calculateTotal(){
    return price*stock;
}

bool product::operator==(const product& other) const{
            return name==other.name;
}

product &product::operator=(const product& other){
      if(this != &other){
        name = other.name;
        price = other.price;
        stock = other.stock;
      }
      return *this;
}

ostream& operator<<(ostream& out ,const product& p){
    out<<"Name: "<<p.name <<endl;
    out<<"Price: "<<p.price<<endl;
    out<<"Stock: "<<p.stock<<endl;

    return out;
}

json product::tojson() const{
    return json{
        {"Name",name},
        {"Price",price},
        {"Stock",stock}
    };
}

product product::fromjson(const json &j){
    return product(
        j.at("Name").get<string>(),
        j.at("Price").get<double>(),
        j.at("Stock").get<int>()
    );
}