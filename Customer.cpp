#include "Customer.h"
#include <iostream>

using namespace std;

// ── Constructors ──
Customer::Customer()
    : AppMember(), budget(0.0), address(""), loyalty("Bronze") {}

Customer::Customer(int id, const string& username, const string& password,
                   const string& email, const string& currentDate,
                   double budget, const string& loyalty)
    : AppMember(id, username, password, email, currentDate),
      budget(budget), address(""), loyalty(loyalty) {}

// ── Getters ──
double Customer::getBudget() const {
    return budget;
}

string Customer::getLoyalty() const {
    return loyalty;
}

string Customer::getAddress() const {
    return address;
}

// ── Setters ──
void Customer::setBudget(double b) {
    budget = b;
}

void Customer::setLoyalty(const string& tier) {
    loyalty = tier;
}

void Customer::setAddress(const string& addr) {
    address = addr;
}

// ── Role ──
string Customer::getRole() const {
    return "Customer";
}

// ── Display ──
void Customer::displayInfo() const {
    cout << *this << "\n"
         << "  Budget  : " << budget << "\n"
         << "  Loyalty : " << loyalty << "\n"
         << "  Address : " << address << "\n";
}

// ── JSON ──
json Customer::toJson() const {
    json j;
    j["id"] = id;
    j["username"] = username;
    j["password"] = password;
    j["email"] = email;
    j["currentDate"] = currentDate;
    j["role"] = "Customer";

    j["budget"] = budget;
    j["address"] = address;
    j["loyalty"] = loyalty;

    return j;
}

void Customer::fromJson(const json& j) {
    id = j.value("id", 0);
    username = j.value("username", "");
    password = j.value("password", "");
    email = j.value("email", "");
    currentDate = j.value("currentDate", "");

    budget = j.value("budget", 0.0);
    address = j.value("address", "");
    loyalty = j.value("loyalty", "Bronze");
}