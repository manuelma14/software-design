#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <memory>
#include "ContactData.h"
#include "Doctor.h"

class Admin {
private:
    static std::string adminId;
    ContactData data;
    std::string password;
    std::unique_ptr<Doctor[]> doctors; // relación 1-N
public:
    // constructor
    Admin(std::string id, ContactData data, std::string password);
    // registro del admin
    void registerUser(); 
    // método para añadir un doctor al sistema
    void addDoctor();
    // gestiona las citas en el sistema: crear, modificar o cancelar
    // quizás en un futuro debería haber un método para cada cosa
    void manageAppointments();
    // gestión de la agenda hospitalaria
    void hospitalSchedule();
};

#endif
