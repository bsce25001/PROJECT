#include "Attendance.h"

Attendance::Attendance() {
    daysPresent = 30;
    totalDays = 30;
}
void Attendance::markAbsent() {
    if(daysPresent > 0) {
        daysPresent--;
    }
}
double Attendance::getAttendancePercentage() {
    if(totalDays == 0) return 0.0;
    return (double)daysPresent / totalDays * 100.0;
}
void Attendance::setDaysPresent(int dp) {
    daysPresent = dp;
}
void Attendance::setTotalDays(int td) {
    totalDays = td;
}