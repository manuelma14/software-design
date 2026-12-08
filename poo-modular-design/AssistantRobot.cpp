#include "AssistantRobot.h"
#include <iostream>

// constructor
AssistantRobot::AssistantRobot(std::string appointmentId, RobotStatus status)
    : appointmentId(appointmentId), status(status) {
    std::cout << "Robot asistente creado para la cita con ID: " << appointmentId << "\n";
}

std::string AssistantRobot::getPatientId() {
    std::cout << "Obteniendo ID del paciente...\n";
    // getIdPaciente();
    return "idPaciente";
}

std::string AssistantRobot::getAppointmentId() {
    std::cout << "Obteniendo ID de la cita...\n";
    return appointmentId;
}

void AssistantRobot::printTicket() {
    std::cout << "Imprimiendo ticket...\n";
}

void AssistantRobot::guidePatient() {
    std::cout << "Acompañando al paciente...\n";
}
