#ifndef BSCE25001_H
#define BSCE25001_H
#include <string>
#include <vector>
#include<iostream>
#include <iomanip>
#include<cstring>
#include<limits>
#include<fstream>   
using namespace std;


class User;
class PriceCalculator;
class cartItem;
template <class T>
class Storage;

template <class T>
class Storage {
private:
    T* data;
    int size;
    int capacity;
//TO GROW ARRAY
    void resize();
public:
    // Constructor
    Storage();

    // Copy Constructor (Deep Copy)
    Storage(const Storage<T>& other);

    // Copy Assignment (Deep Copy)
    Storage<T>& operator=(const Storage<T>& other);

    // Destructor
    ~Storage();

    // Add element
    void add(T item);

    // Get element at index
    T get(int index) const;

    // Get current size
    int getSize() const;

    // Operator Overloading []
    T& operator[](int index);

    // Stream operator (friend)
    template <class U>
    friend ostream& operator<<(ostream& os, const Storage<U>& s);
};
//TEMPLATE CLASS IMPLEMENTATION
// ================= TEMPLATE IMPLEMENTATION (MUST BE IN HEADER) =================

template <class T>
Storage<T>::Storage() : size(0), capacity(4) {
    data = new T[capacity];
}

template <class T>
Storage<T>::Storage(const Storage<T>& other) : size(other.size), capacity(other.capacity) {
    data = new T[capacity];
    for (int i = 0; i < size; i++)
        data[i] = other.data[i];
}

template <class T>
Storage<T>& Storage<T>::operator=(const Storage<T>& other) {
    if (this == &other)
        return *this;

    T* newData = new T[other.capacity];
    for (int i = 0; i < other.size; i++)
        newData[i] = other.data[i];

    delete[] data;
    data = newData;
    size = other.size;
    capacity = other.capacity;
    return *this;
}

template <class T>
Storage<T>::~Storage() {
    delete[] data;
}

template <class T>
void Storage<T>::resize() {
    capacity *= 2;
    T* newData = new T[capacity];
    for (int i = 0; i < size; i++)
        newData[i] = data[i];
    delete[] data;
    data = newData;
}

template <class T>
void Storage<T>::add(T item) {
    if (size == capacity)
        resize();
    data[size++] = item;
}

template <class T>
T Storage<T>::get(int index) const {
    if (index < 0 || index >= size)
        throw out_of_range("Index out of range");
    return data[index];
}

template <class T>
int Storage<T>::getSize() const {
    return size;
}

template <class T>
T& Storage<T>::operator[](int index) {
    if (index < 0 || index >= size)
        throw out_of_range("Index out of range");
    return data[index];
}

template <class U>
ostream& operator<<(ostream& os, const Storage<U>& s) {
    for (int i = 0; i < s.size; i++)
        os << s.data[i] << "\n";
    return os;
}


class cartItem {
private:
    int itemID;
    string name;
    double price;
    int quantity;

public:
    cartItem(int id, string name, double price, int quantity);

    cartItem();

    ~cartItem() {}

    int getProductID() const;
    string getProductName() const;
    double getProductPrice() const;
    int getProductQuantity() const;

    void displayCartItem() const;

    bool operator==(const cartItem &other);
};

//MANAGE SINGLE ORDER
class order {
private:
    int orderID;
    User* user;
    string paymentMethod;
    Storage<cartItem> orderedItems;
    PriceCalculator* priceCalculator;
    string status;

public:
    order(int id, User u);
    order();
    ~order();

    void setPaymentMethod(const string& method);
    string getPaymentMethod() const;

    // Set amounts so placeOrder() works (priceCalculator->getFinalAmount() > 0)
    void setPricing(double baseAmount, double deliveryCharges = 200.0);

    // Optional: attach items from cart into order record
    void addItem(const cartItem& item);
    int  getItemCount() const;

    bool placeOrder();
    void generateInvoice();
    void cancelOrder();
    string getStatus() const;

    bool operator==(const order& other) const;
    void displayOrderDetails() const;
    int getOrderID() const;
};
//ALL ORDERS USING SINGLETON
class orderManager{
private:
Storage<order>* orders;
static orderManager*instance;
orderManager();
public:
static orderManager* getInstance();
void addOrder(order o);
void removeOrder(int orderID);
void displayAllOrders();
~orderManager();

};


class User{
private:
int userID;
string name;
//UserRole role;
public:
User(int id, string n);
User();
~User();
int getUserID() const;
string getName() const;
bool operator==(const User &other) const;
friend ostream& operator<<(ostream &os, const User &u);

};

class Cart {
private:
    Storage<cartItem> items;  

public:
    Cart() = default;
    ~Cart() = default;

    void addItem(const cartItem& item);
    void removeItem(int productID);
    void removeItemByName(const std::string& productName);

    int getItemCount() const;
    cartItem getItem(int index) const;

   
    void clear();
};


class payment {
protected:
    int paymentID;
    double amount;

public:
    payment(int id, double amt);
    virtual ~payment();

    // FIX: return bool (true = success, false = failure)
    virtual bool processPayment() = 0;

    void setAmount(double amt);
    double getAmount() const;

    virtual string getPaymentMethod() = 0;
};

class creditCard : public payment {
private:
    string cardNumber;
    string cardHolderName;
    double creditamount;

public:
    creditCard(int id, double amt, string number, string holder, double creditAmount);

    // FIX: bool return type
    bool processPayment() override;

    string getPaymentMethod() override;
    string getCardNumber() const;
    string getCardHolderName() const;
};

class cashPayment : public payment {
private:
    double cashReceived;

public:
    cashPayment(int id, double amt, double cash);

    // FIX: bool return type
    bool processPayment() override;

    string getPaymentMethod() override;
    double getCashReceived() const;
};

class onlinePayment : public payment {
private:
    double onlineamount;
    string transactionID;

public:
    onlinePayment(int id, double amt, string transactionid, double onlineamt);

    // FIX: bool return type
    bool processPayment() override;

    string getPaymentMethod() override;
    string getTransactionID() const;
};

// DISCOUNT ENGINE (Singleton)

class DiscountEngine {
private:
    static DiscountEngine* instance;
    static double discountRate;

    DiscountEngine(); // private constructor

public:
    static DiscountEngine* getInstance();

    double applyDiscount(double amount);
    double getDiscountRate(double amount);
    double getSavings(double amount);

    ~DiscountEngine();
};





// TAX ENGINE (Singleton)

class TaxEngine {
private:
    static TaxEngine* instance;
    static double GST_RATE;

    TaxEngine(); // private constructor

public:
    static TaxEngine* getInstance();

    double applyTax(double amount);
    double getTaxAmount(double amount);

    static double getGSTRate();

    ~TaxEngine();
};


// PRICE CALCULATOR

class PriceCalculator {
private:
    double baseAmount;
    double deliveryCharges;
    

public:
    PriceCalculator();
    PriceCalculator(double base, double delivery);
    ~PriceCalculator();

   
    double getFinalAmount();
    void printBreakdown();
    double calculateDelivery() const;
    double getBaseAmount() const;
    double getDeliveryCharges() const;

    friend ostream& operator<<(ostream& os, PriceCalculator& p);
};


class Menu{
private:
    DiscountEngine *discountEngine;
    TaxEngine *taxEngine;
    orderManager *om;
    User *currentUser;
    Cart* cart;              

public:
    Menu();
    ~Menu();

    void setCurrentUser(const User& u);  
    void setCart(Cart* c);              

    void displayMainMenu();
    void handleUserInput(int choice);
    void handlecart();
    void viewOrders();
    void handlecheckout();
};
#endif
