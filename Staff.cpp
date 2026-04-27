#include "Staff.h"

void Staff::calculateSalary() {
    double attendancePercent = attendance.getAttendancePercentage();
    int rating = performance.getRating();
    salary = payroll.calculateSalary(attendancePercent, rating);
}