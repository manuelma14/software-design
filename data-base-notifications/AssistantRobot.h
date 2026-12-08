#ifndef ASSISTANTROBOT_H
#define ASSISTANTROBOT_H

#include <iostream>
#include <memory>
#include <string>
#include <chrono> // tiempo
#include <mutex> // acciones en paralelo

// RELACIONES UML
#include "LIDARSensor.h"
#include "LineSensor.h"
#include "ScreenActuator.h"
#include "SpeakerActuator.h"
#include "UltrasonicSensor.h"

/*
// por el momento no sé si esto me convence del todo así que por el momento usaré un string simple
enum RobotStatus {
    escorting,
    assisting,
    available // para no interferir con la función free propia de c++
};
*/

class AssistantRobot {

// Sobrecarga del operador <<
friend std::ostream& operator<<(std::ostream& output, const AssistantRobot& robot);

private:
    int id;
    std::string name;
    std::string status;
    
    std::chrono::steady_clock::time_point activity;
    std::mutex mtx; // protección en paralelo
    
    // RELACIONES UML 1-1
    std::unique_ptr<LIDARSensor> robotLIDAR;
    std::unique_ptr<LineSensor> robotLine;
    std::unique_ptr<ScreenActuator> robotScreen;
    std::unique_ptr<SpeakerActuator> robotSpeaker;
    std::unique_ptr<UltrasonicSensor> robotUltrasonic;
public:
    // constructor
    AssistantRobot(int id, std::string name, std::string status);
    
    std::string getPatientId();
    std::string getAppointmentId();
    void printTicket(); // imprime el ticket con la sala correspondiente tras verificar el paciente y la cita
    
    std::string getStatus();
    int getId();
    std::string getName();
    std::chrono::steady_clock::time_point getActivity();
    
    void guidePatient(int seconds); // o "dummy"
    
    // Sobrecarga del operador <
    bool operator<(const AssistantRobot& other) const;
};



#endif
