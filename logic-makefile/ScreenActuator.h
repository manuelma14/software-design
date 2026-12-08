#ifndef SCREENACTUATOR_H
#define SCREENACTUATOR_H

#include <iostream>

class ScreenActuator {
private:
    std::string type;
    std::string actuatorId;
public:
    // constructor
    ScreenActuator(std::string type, std::string actuatorId);    
    void displayVoice();
};

#endif
