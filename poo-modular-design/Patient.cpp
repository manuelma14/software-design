#include "Patient.h"
#include <iostream>

// constructor
Patient::Patient(std::string id, ContactData data, std::string password)
    : patientId(id), data(data), password(password) {
    std::cout << "Paciente creado con ID: " << id << "\n";
}

// función de registro
void Patient::registerUser() {
    std::cout << "Registrando paciente...\n";
}

Appointment Patient::requestAppointment() {
    std::cout << "Solicitando cita...\n";
    return Appointment();
    // deberá crear una nueva appointment con un puntero probablemente
}

void Patient::manageData() {
    std::cout << "Gestionando datos del paciente...\n";
    // getContactData();
    // std::cout << "Qué dato desea modificar:" ...
} 

void Patient::appointmentHistory() {
    std::cout << "Consultando historial de citas...\n";
}

Appointment Patient::modifyAppointment() {
    std::cout << "Modificando cita...\n";
    return Appointment();
}

void Patient::confirmAttendance() {
    std::cout << "Confirmando asistencia...\n";
}
