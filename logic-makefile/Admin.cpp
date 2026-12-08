#include "Admin.h"
#include <iostream>

// constructor
std::string Admin::adminId = "static";
Admin::Admin(std::string id, ContactData data, std::string password)
    : data(data), password(password) {
    adminId = id; // debido a que es estático, aún no entiendo muy bien esto, pero lo he puesto así debido a que si no no compila
    std::cout << "Administrador creado con ID: " << id << "\n";
}

void Admin::registerUser() {
    std::cout << "Registrando administrador...\n";
}

void Admin::addDoctor() {
    std::cout << "Dando de alta un médico...\n";
    /*
    FUTURO: std::unique_ptr<Doctor> nuevoDoctor = std::make_unique<Doctor>(...);
    */
}

void Admin::manageAppointments() {
    std::cout << "Gestionando citas...\n";
}

void Admin::hospitalSchedule() {
    std::cout << "Accediendo a la agenda hospitalaria...\n";
}
