#ifndef LIDARSENSOR_H
#define LIDARSENSOR_H

#include <iostream>

class LIDARSensor {
private:
    std::string type;
    std::string sensorId;
public:
    // constructor
    LIDARSensor(std::string type, std::string sensorId);
    void scanEnvironment();
};

#endif
