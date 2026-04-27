#include "Employee.h"

int Employee::totalEmployees = 0;
Employee::Employee() {
    name = "";
    id = 0;
    salary = 0.0;
    totalEmployees++;
}
bool Employee::operator==(const Employee& e) {
    return (this->id == e.id);
}
double Employee::operator+(const Employee& e) {
    return this->salary + e.salary;
}
string Employee::getName() {
    return name;
}
int Employee::getId() {
    return id;
}
double Employee::getSalary() {
    return salary;
}
void Employee::setName(string n) {
    name = n;
}
void Employee::setId(int i) {
    id = i;
}
void Employee::setSalary(double s) {
    salary = s;
}
Attendance& Employee::getAttendance() {
    return attendance;
}
Performance& Employee::getPerformance() {
    return performance;
}
int Employee::getTotalEmployees() {
    return totalEmployees;
}