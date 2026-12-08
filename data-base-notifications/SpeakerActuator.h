#ifndef SPEAKERACTUATOR_H
#define SPEAKERACTUATOR_H

#include <iostream>

class SpeakerActuator {
private:
    std::string type;
    std::string actuatorId;
public:
    // constructor
    SpeakerActuator(std::string type, std::string actuatorId);
    void sendInformation();
};

#endif