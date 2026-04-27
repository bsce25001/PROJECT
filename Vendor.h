#pragma once
#ifndef VENDOR_H
#define VENDOR_H

#include "AppMember.h"
#include "VendorLicense.h"
#include <vector>
#include <string>

class Vendor : public AppMember {
protected:
    string storeName;
    vector<string> productIds;
    VendorLicense license;

public:
    Vendor();

    Vendor(int id, const string& username, const string& password,
           const string& email, const string& currentDate,
           const string& storeName,
           const VendorLicense& license);

    // Getters
    string getStoreName() const;
    vector<string> getProductIds() const;
    VendorLicense getLicense() const;

    // IMPORTANT CHANGE: no reference access anymore

    // Controlled setter (ONLY SystemManager/Admin should call)
    void setLicense(const VendorLicense& lic);

    // Store
    void setStoreName(const string& name);

    // Product management
    void addProduct(const string& productId);
    void removeProduct(const string& productId);
    bool hasProduct(const string& productId) const;

    // License check
    bool isLicenseValid(const string& today) const;

    // Overrides
    string getRole() const override;
    void displayInfo() const override;

    json toJson() const override;
    void fromJson(const json& j) override;
};

#endif