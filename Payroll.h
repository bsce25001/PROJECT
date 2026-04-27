#ifndef PAYROLL_H
#define PAYROLL_H

class Payroll {
private:
    double baseSalary;

public:
    Payroll();
    double calculateSalary(double attendancePercent, int rating);
    void setBaseSalary(double bs);
    double getBaseSalary();
};

#endif