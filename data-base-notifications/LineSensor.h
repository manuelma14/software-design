#ifndef LINESENSOR_H
#define LINESENSOR_H

#include <iostream>

class LineSensor {
private:
    std::string type;
    std::string sensorId;
public:
    // constructor
    LineSensor(std::string type, std::string sensorId);
    void followLine();
};

#endif
