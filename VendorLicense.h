#pragma once
#ifndef VENDORLICENSE_H
#define VENDORLICENSE_H

#include <string>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

class VendorLicense {
private:
    string licenseId;
    string issueDate;   // "YYYY-MM-DD"
    string expiryDate;  // "YYYY-MM-DD"
    bool   isActive;
    string category;

public:
    VendorLicense();
    VendorLicense(const string& licenseId,
                  const string& issueDate,
                  const string& expiryDate,
                  const string& category,
                  bool isActive = true);

    // Getters
    string getLicenseId()  const;
    string getIssueDate()  const;
    string getExpiryDate() const;
    bool   getIsActive()   const;
    string getCategory()   const;

    // Setters
    void setActive(bool active);
    void setExpiryDate(const string& date);

    // Validation
    bool isValid(const string& today) const;

    // Serialisation
    json toJson() const;
    void fromJson(const json& j);

    // Operator overload
    bool operator==(const VendorLicense& other) const;
    friend ostream& operator<<(ostream& os, const VendorLicense& lic);
};

#endif