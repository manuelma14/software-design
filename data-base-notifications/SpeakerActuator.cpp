#include "SpeakerActuator.h"
#include <iostream>

// constructor
SpeakerActuator::SpeakerActuator(std::string type, std::string actuatorId)
    : type(type), actuatorId(actuatorId){
    // this->type = type;
    // this->actuatorId = actuatorId;
    std::cout << "Altavoz creado con ID: " << actuatorId << "\n";
}
void SpeakerActuator::sendInformation() {
    std::cout << "Enviando información desde el altavoz...\n";
}
