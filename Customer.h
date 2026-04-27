#pragma once
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "AppMember.h"
#include <string>

class Customer : public AppMember {
private:
    double budget;
    string address;
    string loyalty;

public:
    Customer();
    Customer(int id, const string& username, const string& password,
             const string& email, const string& currentDate,
             double budget = 0.0, const string& loyalty = "Bronze");

    double getBudget() const;
    string getLoyalty() const;
    string getAddress() const;

    void setBudget(double b);
    void setLoyalty(const string& tier);
    void setAddress(const string& addr);

    string getRole() const override;
    void displayInfo() const override;

    json toJson() const override;
    void fromJson(const json& j) override;
};

#endif