#include "Manager.h"

Manager::Manager() {
    teamCount = 0;
    for(int i = 0; i < 5; i++) team[i] = nullptr;
}
void Manager::calculateSalary() {
    double attendancePercent = attendance.getAttendancePercentage();
    int rating = performance.getRating();
    salary = payroll.calculateSalary(attendancePercent, rating);
    salary += teamCount * 500;
}
void Manager::addToTeam(Employee* e) {
    if(teamCount < 5) {
        team[teamCount++] = e;
    }
}