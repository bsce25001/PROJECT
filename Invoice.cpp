#include "Invoice.h"

Invoice::Invoice()
    : orderID(0), userID(0), userName(""), amount(0.0), paymentMethod("N/A"), status("N/A") {}

int Invoice::getOrderID() const { return orderID; }
int Invoice::getUserID() const { return userID; }
string Invoice::getUserName() const { return userName; }
double Invoice::getAmount() const { return amount; }
string Invoice::getPaymentMethod() const { return paymentMethod; }
string Invoice::getStatus() const { return status; }

void Invoice::setOrderID(int v) { orderID = v; }
void Invoice::setUserID(int v) { userID = v; }
void Invoice::setUserName(const string& v) { userName = v; }
void Invoice::setAmount(double v) { amount = v; }
void Invoice::setPaymentMethod(const string& v) { paymentMethod = v; }
void Invoice::setStatus(const string& v) { status = v; }

bool Invoice::tryParse(const json& j, Invoice& out) {
    try {
        if (!j.is_object()) return false;
        if (!j.contains("orderID") || !j.contains("customer") || !j.contains("amount")) return false;

        json cust = j["customer"];
        if (!cust.contains("id") || !cust.contains("name")) return false;

        out.setOrderID(j["orderID"].get<int>());
        out.setUserID(cust["id"].get<int>());
        out.setUserName(cust["name"].get<string>());
        out.setAmount(j["amount"].get<double>());

        out.setPaymentMethod(j.contains("paymentMethod") ? j["paymentMethod"].get<string>() : "N/A");
        out.setStatus(j.contains("status") ? j["status"].get<string>() : "N/A");
        return true;
    } catch (...) {
        return false;
    }
}

json Invoice::toJson() const {
    json j;
    j["orderID"] = orderID;
    j["customer"]["id"] = userID;
    j["customer"]["name"] = userName;
    j["amount"] = amount;
    j["paymentMethod"] = paymentMethod;
    j["status"] = status;
    return j;
}