#include "UltrasonicSensor.h"
#include <iostream>

// constructor
UltrasonicSensor::UltrasonicSensor(std::string type, std::string sensorId)
    : type(type), sensorId(sensorId) {
    std::cout << "Sensor de ultrasonidos creado con ID: " << sensorId << "\n";
}

bool UltrasonicSensor::detectObstacle() {
    std::cout << "Detectando obstáculo...\n";
    return false;
}