#ifndef PERFORMANCE_H
#define PERFORMANCE_H
#include <string>
using namespace std;

class Performance {
private:
    int rating;

public:
    Performance();
    void setRating(int r);
    int getRating();
    string getPerformanceLevel();
};

#endif