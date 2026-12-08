#ifndef ULTRASONICSENSOR_H
#define ULTRASONICSENSOR_H

#include <iostream>

class UltrasonicSensor {
private:
    std::string type;
    std::string sensorId;
public:
    // constructor
    UltrasonicSensor(std::string type, std::string sensorId);
    bool detectObstacle();
};

#endif
