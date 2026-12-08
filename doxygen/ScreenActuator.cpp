#include "ScreenActuator.h"
#include <iostream>

// constructor
ScreenActuator::ScreenActuator(std::string type, std::string actuatorId)
    : type(type), actuatorId(actuatorId) {
    std::cout << "Pantalla creada con ID: " << actuatorId << "\n";
}

void ScreenActuator::displayVoice() {
    std::cout << "Mostrando voz en la pantalla...\n";
}
