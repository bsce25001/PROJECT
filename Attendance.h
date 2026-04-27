#ifndef ATTENDANCE_H
#define ATTENDANCE_H

class Attendance {
private:
    int daysPresent;
    int totalDays;

public:
    Attendance();
    void markAbsent();
    double getAttendancePercentage();
    void setDaysPresent(int dp);
    void setTotalDays(int td);
};

#endif