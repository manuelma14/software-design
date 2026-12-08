#include "LIDARSensor.h"
#include <iostream>

// constructor
LIDARSensor::LIDARSensor(std::string type, std::string sensorId)
    : type(type), sensorId(sensorId) {
    std::cout << "Sensor LIDAR creado con ID: " << sensorId << "\n";
}

void LIDARSensor::scanEnvironment() {
    std::cout << "Escaneando entorno con LIDAR...\n";
}
