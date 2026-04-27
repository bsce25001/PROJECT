#include "Performance.h"

Performance::Performance() {
    rating = 3;
}
void Performance::setRating(int r) {
    if(r >= 1 && r <= 5) {
        rating = r;
    }
}
int Performance::getRating() {
    return rating;
}
string Performance::getPerformanceLevel() {
    if(rating == 5) return "Excellent";
    if(rating == 4) return "Good";
    if(rating == 3) return "Average";
    if(rating == 2) return "Below Average";
    return "Poor";
}