#include "VendorLicense.h"
#include <iostream>

using namespace std;

// ── Constructors ──────────────────────────────────────────────────────────────

VendorLicense::VendorLicense()
    : licenseId(""), issueDate(""), expiryDate(""), isActive(false), category("") {}

VendorLicense::VendorLicense(const string& licenseId,
                             const string& issueDate,
                             const string& expiryDate,
                             const string& category,
                             bool isActive)
    : licenseId(licenseId),
      issueDate(issueDate),
      expiryDate(expiryDate),
      isActive(isActive),
      category(category) {}

// ── Getters ───────────────────────────────────────────────────────────────────

string VendorLicense::getLicenseId()  const { return licenseId; }
string VendorLicense::getIssueDate()  const { return issueDate; }
string VendorLicense::getExpiryDate() const { return expiryDate; }
bool   VendorLicense::getIsActive()   const { return isActive; }
string VendorLicense::getCategory()   const { return category; }

// ── Setters ───────────────────────────────────────────────────────────────────

void VendorLicense::setActive(bool active) {
    isActive = active;
}

void VendorLicense::setExpiryDate(const string& date) {
    expiryDate = date;
}

// ── Validation ────────────────────────────────────────────────────────────────

bool VendorLicense::isValid(const string& today) const {
    return isActive && (expiryDate >= today);
}

// ── Serialisation ─────────────────────────────────────────────────────────────

json VendorLicense::toJson() const {
    json j;
    j["licenseId"]  = licenseId;
    j["issueDate"]  = issueDate;
    j["expiryDate"] = expiryDate;
    j["isActive"]   = isActive;
    j["category"]   = category;
    return j;
}

void VendorLicense::fromJson(const json& j) {
    licenseId  = j.at("licenseId").get<string>();
    issueDate  = j.at("issueDate").get<string>();
    expiryDate = j.at("expiryDate").get<string>();
    isActive   = j.at("isActive").get<bool>();
    category   = j.at("category").get<string>();
}

// ── Operator overloads ────────────────────────────────────────────────────────

bool VendorLicense::operator==(const VendorLicense& other) const {
    return licenseId == other.licenseId;
}

ostream& operator<<(ostream& os, const VendorLicense& lic) {
    os << "License[" << lic.licenseId << "] "
       << "Category: " << lic.category
       << " | Expiry: " << lic.expiryDate
       << " | Active: " << (lic.isActive ? "Yes" : "No");
    return os;
}