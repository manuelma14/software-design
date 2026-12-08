#include "LineSensor.h"
#include <iostream>

// constructor
LineSensor::LineSensor(std::string type, std::string sensorId)
    : type(type), sensorId(sensorId) {
    std::cout << "Sensor de líneas creado con ID: " << sensorId << "\n";
}

void LineSensor::followLine() {
    std::cout << "Siguiendo línea...\n";
}

