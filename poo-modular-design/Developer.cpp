#include "Developer.h"
#include <iostream>

// constructor
Developer::Developer(std::string id, std::string data, std::string password)
    : developerId(id), data(data), password(password) {
    std::cout << "Desarrollador creado con ID: " << id << "\n";
}

void Developer::addAdmin() {
    std::cout << "Dando de alta un administrador...\n";
    /*
    FUTURO: std::unique_ptr<Admin> nuevoAdmin = std::make_unique<Admin>(...);
    */
}

void Developer::registerUser() {
    std::cout << "Registrando desarrollador...\n";
}
