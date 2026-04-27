#include "Vendor.h"
#include <iostream>

using namespace std;

Vendor::Vendor()
    : AppMember(), storeName(""), license() {}

Vendor::Vendor(int id, const string& username, const string& password,
               const string& email, const string& currentDate,
               const string& storeName,
               const VendorLicense& license)
    : AppMember(id, username, password, email, currentDate),
      storeName(storeName),
      license(license) {}

// ── Getters ──
string Vendor::getStoreName() const {
    return storeName;
}

vector<string> Vendor::getProductIds() const {
    return productIds;
}

VendorLicense Vendor::getLicense() const {
    return license;
}

// ── License setter ──
void Vendor::setLicense(const VendorLicense& lic) {
    license = lic;
}

// ── Store setter ──
void Vendor::setStoreName(const string& name) {
    storeName = name;
}

// ── ADD PRODUCT ──
void Vendor::addProduct(const string& productId) {
    for (size_t i = 0; i < productIds.size(); i++) {
        if (productIds[i] == productId)
            return;
    }
    productIds.push_back(productId);
}

// ── REMOVE PRODUCT ──
void Vendor::removeProduct(const string& productId) {
    vector<string> temp;

    for (size_t i = 0; i < productIds.size(); i++) {
        if (productIds[i] != productId)
            temp.push_back(productIds[i]);
    }

    productIds = temp;
}

// ── HAS PRODUCT ──
bool Vendor::hasProduct(const string& productId) const {
    for (size_t i = 0; i < productIds.size(); i++) {
        if (productIds[i] == productId)
            return true;
    }
    return false;
}

// ── VALID LICENSE ──
bool Vendor::isLicenseValid(const string& today) const {
    return license.isValid(today);
}

// ── ROLE ──
string Vendor::getRole() const {
    return "Vendor";
}

// ── DISPLAY ──
void Vendor::displayInfo() const {
    cout << *this << "\n"
         << "  Store   : " << storeName << "\n"
         << "  Products: " << productIds.size() << "\n"
         << "  License : " << license << "\n";
}

// ── JSON ──
json Vendor::toJson() const {
    json j;

    j["id"] = id;
    j["username"] = username;
    j["password"] = password;
    j["email"] = email;
    j["currentDate"] = currentDate;
    j["role"] = "Vendor";

    j["storeName"] = storeName;
    j["productIds"] = productIds;
    j["license"] = license.toJson();

    return j;
}

void Vendor::fromJson(const json& j) {
    id = j.value("id", 0);
    username = j.value("username", "");
    password = j.value("password", "");
    email = j.value("email", "");
    currentDate = j.value("currentDate", "");

    storeName = j.value("storeName", "");
    productIds = j.value("productIds", vector<string>());

    license.fromJson(j["license"]);
}