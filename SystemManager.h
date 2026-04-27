#pragma once
#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include <memory>
#include <vector>
#include <string>
#include "json.hpp"

#include "AppMember.h"
#include "Customer.h"
#include "Vendor.h"
#include "Admin.h"
#include "VendorLicense.h"

using namespace std;

class SystemManager {
private:
    static SystemManager* instance;

    SystemManager();
    SystemManager(const SystemManager&) = delete;
    SystemManager& operator=(const SystemManager&) = delete;

    vector<shared_ptr<AppMember>> members;
    int nextId;
    string dataFilePath;

    int generateId();

public:
    static SystemManager* getInstance();
    static void destroyInstance();

    // register
    int registerCustomer(const string& username,
                         const string& password,
                         const string& email,
                         const string& date,
                         double budget);

    int registerVendor(const string& username,
                       const string& password,
                       const string& email,
                       const string& date,
                       const string& storeName,
                       const VendorLicense& license);

    int registerAdmin(const string& username,
                      const string& password,
                      const string& email,
                      const string& date);

    // login
    shared_ptr<AppMember> login(const string& username,
                                const string& password) const;

    shared_ptr<AppMember> getMember(int id) const;

    // admin actions
    bool deleteMember(int adminId, int targetId);
    bool updateCustomerLoyalty(int adminId, int customerId, const string& loyalty);
    bool issueVendorLicense(int adminId, int vendorId, const VendorLicense& license);
    bool cancelVendorLicense(int adminId, int vendorId);

    // display
    void listAllMembers() const;
    int totalMembers() const;

    // persistence (REAL)
    void setDataFile(const string& path);
    bool saveToFile() const;
    bool loadFromFile();

    friend ostream& operator<<(ostream& os, const SystemManager& sm);
};

#endif