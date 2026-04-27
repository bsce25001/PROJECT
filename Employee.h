#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include <string>
#include "Attendance.h"
#include "Performance.h"
#include "Payroll.h"
using namespace std;

class Employee {
protected:
    string name;
    int id;
    double salary;
    Attendance attendance;
    Performance performance;
    Payroll payroll;
    static int totalEmployees;

public:
    Employee();
    virtual void calculateSalary() = 0;
    bool operator==(const Employee& e);
    double operator+(const Employee& e);
    friend void generateReport(Employee& e);
    string getName();
    int getId();
    double getSalary();
    void setName(string n);
    void setId(int i);
    void setSalary(double s);
    Attendance& getAttendance();
    Performance& getPerformance();
    static int getTotalEmployees();
};

#endif