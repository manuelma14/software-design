#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <iostream>

// todo en un mismo lugar y evitamos arrays
struct TimeData {
    int hour;
    int minute;
    int second;
};

class Schedule {
private:
    TimeData time;
    std::string structure; 
public:
    // constructor
    Schedule(TimeData time, std::string structure);
    void viewSchedule();
};

#endif
