#include "Doctor.h"
#include <iostream>

// constructor de la clase
Doctor::Doctor(std::string id, ContactData data, std::string password, std::string specialty)
    : doctorId(id), data(data), password(password), specialty(specialty) {
    std::cout << "Médico creado con ID: " << id << "\n";
}

void Doctor::registerUser() {
    std::cout << "Registrando médico...\n";
}

void Doctor::showSchedule() {
    std::cout << "Mostrando horario médico...\n";
    // aún no sé muy bien como hacerlo
}

std::string Doctor::getAgenda() {
    std::cout << "Obteniendo agenda médica...\n";
    return "Agenda Médica";
    // return agenda.get();
}

void Doctor::registerAttendance() {
    std::cout << "Registrando asistencia...\n";
    /* 
    Seleccione una opción:
        1. El paciente asistió
        2. El paciente no asistió
        ...
    */
}

void Doctor::writeConsultNotes() {
    std::cout << "Agregando notas de consulta...\n";
    // deberá poder añadir notas sobre la consulta mediante un std::cin
}
