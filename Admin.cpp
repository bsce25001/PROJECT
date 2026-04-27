#include "Admin.h"
#include <iostream>

using namespace std;

// Constructors
Admin::Admin()
    : AppMember() {}

Admin::Admin(int id,
             const string& username,
             const string& password,
             const string& email,
             const string& currentDate)
    : AppMember(id, username, password, email, currentDate) {}

// Role
string Admin::getRole() const {
    return "Admin";
}

// Display
void Admin::displayInfo() const {
    cout << *this << "\n"
         << "  Role: System Administrator\n";
}

// JSON
json Admin::toJson() const {
    json j;
    j["id"] = id;
    j["username"] = username;
    j["password"] = password;
    j["email"] = email;
    j["currentDate"] = currentDate;
    j["role"] = "Admin";
    return j;
}

void Admin::fromJson(const json& j) {
    id = j.value("id", 0);
    username = j.value("username", "");
    password = j.value("password", "");
    email = j.value("email", "");
    currentDate = j.value("currentDate", "");
}