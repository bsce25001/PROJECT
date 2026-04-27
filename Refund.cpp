#include "Refund.h"
#include "json.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>

using json = nlohmann::json;
using namespace std;

Refund::Refund() : Return() {
    status = "Pending";
}

Refund::Refund(int id, float amt, string s) : Return(id, amt) {
    status = s;
}

Refund::Refund(const Refund &obj) {
    this->returnID = obj.returnID;
    this->amount = obj.amount;
    this->status = obj.status;
}

Refund::~Refund() {
    cout << "Refund object destroyed\n";
}

void Refund::processReturn() {
    cout << "\n=== REFUND DETAILS ===\n";
    cout << "Refund ID: " << returnID << endl;
    cout << "Amount Refunded: $" << amount << endl;
    cout << "Status: " << status << endl;
    cout << "===================================\n" << endl;
}

void Refund::saveToJSON(const string& filename) {
    json j;
    j["returnID"] = returnID;
    j["amount"] = amount;
    j["status"] = status;
    j["type"] = "Refund";
    j["refundIssued"] = true;

    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "[REFUND] Error: Could not open file for writing: " << filename << "\n";
        return;
    }
    out << setw(4) << j << endl;
    out.close();
}

void Refund::loadFromJSON(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "[REFUND] Error: Could not open file for reading: " << filename << "\n";
        return;
    }

    if (in.peek() == ifstream::traits_type::eof()) {
        cerr << "[REFUND] Error: File is empty: " << filename << "\n";
        return;
    }

    json j;
    try {
        in >> j;
    } catch (...) {
        cerr << "[REFUND] Error: Invalid JSON in file: " << filename << "\n";
        return;
    }

    if (j.is_object() && !j.empty()) {
        // safer reads
        returnID = j.value("returnID", 0);
        amount = j.value("amount", 0.0f);
        status = j.value("status", string("Pending"));

        cout << "\n=== LOADED REFUND ===\n";
        cout << "ID: " << returnID << endl;
        cout << "Amount: $" << amount << endl;
        cout << "Status: " << status << endl;
        cout << "====================\n" << endl;
    }
}

Refund Refund::createFromUser() {
    int id;
    float amount;
    int choice;
    string status;

    cout << "\n=== CREATE REFUND ===\n";
    cout << "Enter Refund ID: ";
    cin >> id;
    cout << "Enter Amount to Refund: $";
    cin >> amount;

    cout << "\nSelect Status:\n";
    cout << "1. Pending\n";
    cout << "2. Approved\n";
    cout << "3. Rejected\n";
    cout << "4. Completed\n";
    cout << "Choice (1-4): ";
    cin >> choice;

    switch (choice) {
        case 1: status = "Pending";   break;
        case 2: status = "Approved";  break;
        case 3: status = "Rejected";  break;
        case 4: status = "Completed"; break;
        default: status = "Pending";  break;
    }

    Refund r(id, amount, status);
    r.processReturn();

    string filename = "refund_" + to_string(id) + ".json";
    r.saveToJSON(filename);

    return r;
}

string Refund::getStatus() const {
    return status;
}