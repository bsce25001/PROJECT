#ifndef MANAGER_H
#define MANAGER_H
#include "Employee.h"

class Manager : public Employee {
private:
    Employee* team[5];
    int teamCount;

public:
    Manager();
    void calculateSalary();
    void addToTeam(Employee* e);
};

#endif