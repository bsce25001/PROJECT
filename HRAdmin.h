#pragma once
#ifndef HRADMIN_H
#define HRADMIN_H

#include "Employee.h"
#include "Staff.h"
#include "Manager.h"
#include "InventoryControl.h"

// HR/Admin module for employees/managers/inventory (NOT AppMember admin)
class HRAdmin {
private:
    Employee* employees[50];
    int empCount;

    Manager* managers[10];
    int managerCount;

    InventoryControl inventory[50];
    int productCount;

    static HRAdmin* instance;

    HRAdmin(); // private ctor (singleton)

public:
    static HRAdmin* getInstance();

    bool addEmployee(Employee* e);
    bool addManager(Manager* m);

    void assignToManager(Manager* m, Employee* e);
    void processSalaries();

    void addProduct(const InventoryControl& p);

    void saveToFile();
    void loadFromFile();
};

#endif // HRADMIN_H