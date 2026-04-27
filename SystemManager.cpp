#include "SystemManager.h"
#include <iostream>
#include <fstream>

using namespace std;

SystemManager* SystemManager::instance = nullptr;

// ───────── Constructor ─────────
SystemManager::SystemManager() {
    nextId = 1;
}

// ───────── Singleton ─────────
SystemManager* SystemManager::getInstance() {
    if (!instance)
        instance = new SystemManager();
    return instance;
}

void SystemManager::destroyInstance() {
    delete instance;
    instance = nullptr;
}

// ───────── ID ─────────
int SystemManager::generateId() {
    return nextId++;
}

// ───────── REGISTER ─────────
int SystemManager::registerCustomer(const string& u, const string& p,
    const string& e, const string& d, double b) {

    int id = generateId();
    members.push_back(make_shared<Customer>(id, u, p, e, d, b));
    return id;
}

int SystemManager::registerVendor(const string& u, const string& p,
    const string& e, const string& d,
    const string& store, const VendorLicense& lic) {

    int id = generateId();
    members.push_back(make_shared<Vendor>(id, u, p, e, d, store, lic));
    return id;
}

int SystemManager::registerAdmin(const string& u, const string& p,
    const string& e, const string& d) {

    int id = generateId();
    members.push_back(make_shared<Admin>(id, u, p, e, d));
    return id;
}

// ───────── LOGIN ─────────
shared_ptr<AppMember> SystemManager::login(const string& u,
                                           const string& p) const {
    for (size_t i = 0; i < members.size(); i++) {
        if (members[i]->getUsername() == u &&
            members[i]->checkPassword(p))
            return members[i];
    }
    return nullptr;
}

// ───────── GET MEMBER ─────────
shared_ptr<AppMember> SystemManager::getMember(int id) const {
    for (size_t i = 0; i < members.size(); i++) {
        if (members[i]->getId() == id)
            return members[i];
    }
    return nullptr;
}

// ───────── ADMIN CHECK ─────────
bool isAdmin(shared_ptr<AppMember> u) {
    return u && u->getRole() == "Admin";
}

// ───────── DELETE ─────────
bool SystemManager::deleteMember(int adminId, int targetId) {

    auto admin = getMember(adminId);
    if (!isAdmin(admin)) return false;

    for (size_t i = 0; i < members.size(); i++) {
        if (members[i]->getId() == targetId) {
            members.erase(members.begin() + i);
            return true;
        }
    }
    return false;
}

// ───────── SAVE TO FILE (REAL JSON) ─────────
bool SystemManager::saveToFile() const {
    ofstream file(dataFilePath);
    if (!file.is_open()) return false;

    json j;
    j["members"] = json::array();

    for (size_t i = 0; i < members.size(); i++) {
        j["members"].push_back(members[i]->toJson());
    }

    file << j.dump(4);
    return true;
}

// ───────── LOAD FROM FILE (REAL JSON) ─────────
bool SystemManager::loadFromFile() {
    ifstream file(dataFilePath);
    if (!file.is_open()) return false;

    json j;
    file >> j;

    members.clear();

    if (!j.contains("members")) return false;

    for (auto& item : j["members"]) {

        string role = item.value("role", "");

        if (role == "Customer") {
            auto obj = make_shared<Customer>();
            obj->fromJson(item);
            members.push_back(obj);
        }
        else if (role == "Vendor") {
            auto obj = make_shared<Vendor>();
            obj->fromJson(item);
            members.push_back(obj);
        }
        else if (role == "Admin") {
            auto obj = make_shared<Admin>();
            obj->fromJson(item);
            members.push_back(obj);
        }
    }

    return true;
}

// ───────── DISPLAY ─────────
void SystemManager::listAllMembers() const {
    for (size_t i = 0; i < members.size(); i++) {
        members[i]->displayInfo();
    }
}

// ───────── TOTAL ─────────
int SystemManager::totalMembers() const {
    return members.size();
}

// ───────── FILE PATH ─────────
void SystemManager::setDataFile(const string& path) {
    dataFilePath = path;
}

// ───────── PRINT ─────────
ostream& operator<<(ostream& os, const SystemManager& sm) {
    os << "SystemManager: " << sm.members.size() << " members";
    return os;
}