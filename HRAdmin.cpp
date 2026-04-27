#include "HRAdmin.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

HRAdmin* HRAdmin::instance = nullptr;

HRAdmin::HRAdmin() {
    empCount = 0;
    managerCount = 0;
    productCount = 0;

    for (int i = 0; i < 50; i++) employees[i] = nullptr;
    for (int i = 0; i < 10; i++) managers[i] = nullptr;
}

HRAdmin* HRAdmin::getInstance() {
    if (instance == nullptr) {
        instance = new HRAdmin();
    }
    return instance;
}

bool HRAdmin::addEmployee(Employee* e) {
    if (empCount < 50) {
        employees[empCount++] = e;
        return true;
    }
    return false;
}

bool HRAdmin::addManager(Manager* m) {
    if (managerCount < 10) {
        managers[managerCount++] = m;
        return true;
    }
    return false;
}

void HRAdmin::assignToManager(Manager* m, Employee* e) {
    for (int i = 0; i < managerCount; i++) {
        if (managers[i] == m) {
            m->addToTeam(e);
            break;
        }
    }
}

void HRAdmin::processSalaries() {
    for (int i = 0; i < empCount; i++) {
        if (employees[i] != nullptr) {
            employees[i]->calculateSalary();
        }
    }
    for (int i = 0; i < managerCount; i++) {
        if (managers[i] != nullptr) {
            managers[i]->calculateSalary();
        }
    }
}

void HRAdmin::addProduct(const InventoryControl& p) {
    if (productCount < 50) {
        inventory[productCount++] = p;
    }
}

void HRAdmin::saveToFile() {
    ofstream file("employees.txt");
    for (int i = 0; i < empCount; i++) {
        if (employees[i] != nullptr) {
            file << employees[i]->getName() << "\n";
            file << employees[i]->getId() << "\n";
            file << employees[i]->getSalary() << "\n";
        }
    }
    file.close();

    ofstream file2("managers.txt");
    for (int i = 0; i < managerCount; i++) {
        if (managers[i] != nullptr) {
            file2 << managers[i]->getName() << "\n";
            file2 << managers[i]->getId() << "\n";
            file2 << managers[i]->getSalary() << "\n";
        }
    }
    file2.close();
}

void HRAdmin::loadFromFile() {
    ifstream file("employees.txt");
    if (!file.is_open()) return;

    string name;
    int id;
    double salary;

    // NOTE: your file format is one value per line, but operator>> ignores newlines, so it still works.
    while (file >> name >> id >> salary) {
        Employee* e = new Staff();
        e->setName(name);
        e->setId(id);
        e->setSalary(salary);
        addEmployee(e);
    }
    file.close();
}