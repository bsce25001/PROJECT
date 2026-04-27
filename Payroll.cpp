#include "Payroll.h"

Payroll::Payroll() {
    baseSalary = 30000.0;
}
double Payroll::calculateSalary(double attendancePercent, int rating) {
    double salary = baseSalary;
    if (attendancePercent >= 90) {
        salary += 5000;
    }
    else if (attendancePercent >= 75) {
        salary += 2000;
    }
    else if(attendancePercent < 60) {
        salary -= 3000;
    }
    salary += (rating - 3) * 2000;
    if(salary < 0) salary = 0;
    
    return salary;
}
void Payroll::setBaseSalary(double bs) {
    baseSalary = bs;
}
double Payroll::getBaseSalary() {
    return baseSalary;
}