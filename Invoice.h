#ifndef INVOICE_H
#define INVOICE_H

#include <string>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

class Invoice {
private:
    int orderID;
    int userID;
    string userName;
    double amount;
    string paymentMethod;
    string status;

public:
    Invoice();

    int getOrderID() const;
    int getUserID() const;
    string getUserName() const;
    double getAmount() const;
    string getPaymentMethod() const;
    string getStatus() const;

    void setOrderID(int v);
    void setUserID(int v);
    void setUserName(const string& v);
    void setAmount(double v);
    void setPaymentMethod(const string& v);
    void setStatus(const string& v);

    static bool tryParse(const json& j, Invoice& out);
    json toJson() const;
};

#endif