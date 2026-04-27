#include "Report.h"
#include <iostream>
#include <fstream>
using namespace std;

void generateReport(Employee& e) {
    ofstream file("report.txt", ios::app);
    file << "Employee Report" << endl;
    file << "Name: " << e.name << endl;
    file << "ID: " << e.id << endl;
    file << "Salary: " << e.salary << endl;
    file << "Attendance Percentage: " << e.attendance.getAttendancePercentage() << "%" << endl;
    file << "Performance Rating: " << e.performance.getRating() << endl;
    file << "Performance Level: " << e.performance.getPerformanceLevel() << endl;
    
    file.close();
}