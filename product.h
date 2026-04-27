#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>
using namespace std;
#include "json.hpp"
using json = nlohmann::json;


class product{
    protected:
    string name ;
    double price ;
    int stock;

    public:
    product(string name= "" , double price = 0.0 , int stock = 0);
    product(const product &other);
    virtual ~product();


    string getname() const;
    double getprice() const;
    int getstock() const;

    void setname(string n);
    void setprice( double p);
    void setstock(int s);

    virtual void display() const;
    virtual int calculateTotal();
    
    
    bool operator==(const product& other) const;
    product &operator=(const product &other);
    friend ostream& operator<<(ostream& out ,const product &p);


    virtual void checkfreshness() const;
    virtual json tojson() const;
    static product fromjson(const json &j);




};


#endif