#include "Patient.h"
#include <iostream>

// constructor
Patient::Patient(int id, const std::string& password, sqlite3* db) : Users(id, password), db(db), rc(0), option(0) {}

std::shared_ptr<Users> Patient::clone(int id, const std::string& password) const {
    return std::make_shared<Patient>(id, password, this->db);
}

void Patient::run(){
    while (option != 3) { // protección de la entrada
        showMenu(); // cout del menú
        std::cin >> option; // lectura por terminal
        handleOption(option); // llamada a la función que deriva a un switch para cada caso
    }
}

void Patient::showMenu() {
    std::cout << "\n------------------------------------- \n\n"
    << "\033[1;38;5;209m"
    << "MENÚ PACIENTE\n"
    << "Seleccione una opción:\n"
    << "1. Solicitar cita\n"
    << "2. Ver mis citas\n"
    // modificar/eliminar cita
    // confirmar asistencia
    // modificación datos personales
    << "3. Cerrar sesión\n"
    << "\033[0m"
    << "\n------------------------------------- \n\n";
}

void Patient::handleOption(int option) {
    switch (option) {
        case 1:
            // requestAppointment();
            std::cout << "Solicitando cita...\n";
            break;
        case 2:
            // showAppointments();
            std::cout << "Consultando historial de citas...\n";
            break;
        case 3:
            std::cout << "Cerrando sesión... Regresando al menú prinicipal \n";
            break;
        default:
            std::cout << "Opción no válida. Intente de nuevo.\n"; // vuelve a derivar al menú y luego al cin
            break;
    }
}


std::string Patient::getRole() const {
    return "patient";
}
/*
Appointment Patient::requestAppointment() {
    std::cout << "Solicitando cita...\n";
    return Appointment();
    // deberá crear una nueva appointment con un puntero probablemente
}
*/

void Patient::manageData() {
    std::cout << "Gestionando datos del paciente...\n";
    // getContactData();
    // std::cout << "Qué dato desea modificar:" ...
} 

void Patient::showAppointments() {
    std::cout << "Consultando historial de citas...\n";
}
/*
Appointment Patient::modifyAppointment() {
    std::cout << "Modificando cita...\n";
    return Appointment();
}
*/

void Patient::confirmAttendance() {
    std::cout << "Confirmando asistencia...\n";
}
