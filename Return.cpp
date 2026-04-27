#include "Return.h"
#include "json.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>

using json = nlohmann::json;
using namespace std;

Return::Return() : returnID(0), amount(0.0f) {}

Return::Return(int id, float amt) : returnID(id), amount(amt) {}

Return::~Return() {}

void Return::setAmount(float a) {
    amount = a;
}

int Return::getReturnID() const {
    return returnID;
}

float Return::getAmount() const {
    return amount;
}

Return Return::operator+(const Return &obj) {
    // combine return amounts; keep this object's ID
    Return result(*this);      // uses compiler-generated copy ctor
    result.amount += obj.amount;
    return result;
}

ostream& operator<<(ostream& os, const Return& r) {
    os << "Return ID: " << r.returnID << ", Amount: $" << r.amount;
    return os;
}

void Return::processReturn() {
    cout << "\n=== RETURN DETAILS ===\n";
    cout << "Return ID: " << returnID << '\n';
    cout << "Amount: $" << amount << '\n';
    cout << "======================\n\n";
}

void Return::saveToJSON(const string& filename) {
    json j;
    j["returnID"] = returnID;
    j["amount"] = amount;
    j["type"] = "Return";

    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cerr << "[RETURN] Error: Could not open file for writing: " << filename << "\n";
        return;
    }
    out << setw(4) << j << '\n';
}

void Return::loadFromJSON(const string& filename) {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cerr << "[RETURN] Error: Could not open file for reading: " << filename << "\n";
        return;
    }

    if (in.peek() == ifstream::traits_type::eof()) {
        cerr << "[RETURN] Error: File is empty: " << filename << "\n";
        return;
    }

    json j;
    try {
        in >> j;
    } catch (...) {
        cerr << "[RETURN] Error: Invalid JSON in file: " << filename << "\n";
        return;
    }

    if (!j.is_object()) {
        cerr << "[RETURN] Error: JSON is not an object in file: " << filename << "\n";
        return;
    }

    returnID = j.value("returnID", 0);
    amount = j.value("amount", 0.0f);

    cout << "\n=== LOADED RETURN ===\n";
    cout << "ID: " << returnID << '\n';
    cout << "Amount: $" << amount << '\n';
    cout << "=====================\n\n";
}