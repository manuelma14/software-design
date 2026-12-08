#include "Appointment.h"
#include <iostream>

// para el retorno de las funciones que deben devolver una cita en la clase Paciente
Appointment::Appointment() { 
    appointmentId = "noID";
    info = {"unknown", "00-00-0000", "00:00"};
    status = scheduled;
}
// a futuro este método será eliminado por lo que es temporal

Appointment::Appointment(std::string id, AppointmentInfo info, AppointmentStatus status)
    : appointmentId(id), info(info), status(status) {
    std::cout << "Cita creada con ID: " << id << "\n";
}

void Appointment::showId() {
    std::cout << "ID de la cita: " << appointmentId << "\n";
    // getID();
}

void Appointment::showInfo() {
    std::cout << "Lugar: " << info.place << ", Fecha: " << info.date << ", Hora: " << info.time << "\n";
}

AppointmentStatus Appointment::getStatus() {
    return status;
}
