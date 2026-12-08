#ifndef ASSISTANTROBOT_H
#define ASSISTANTROBOT_H

#include <iostream>
#include <memory>
// RELACIONES UML
#include "LIDARSensor.h"
#include "LineSensor.h"
#include "ScreenActuator.h"
#include "SpeakerActuator.h"
#include "UltrasonicSensor.h"

enum RobotStatus {
    escorting,
    assisting,
    available // para no interferir con la función free propia de c++
};

class AssistantRobot {
private:
    std::string appointmentId;
    RobotStatus status;
    // RELACIONES UML 1-1
    std::unique_ptr<LIDARSensor> robotLIDAR;
    std::unique_ptr<LineSensor> robotLine;
    std::unique_ptr<ScreenActuator> robotScreen;
    std::unique_ptr<SpeakerActuator> robotSpeaker;
    std::unique_ptr<UltrasonicSensor> robotUltrasonic;
public:
    // constructor
    AssistantRobot(std::string appointmentId, RobotStatus status);
    std::string getPatientId();
    std::string getAppointmentId();
    // imprime el ticket con la sala correspondiente tras verificar el paciente y la cita
    void printTicket();
    void guidePatient();
};

#endif
