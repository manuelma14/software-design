#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <memory>
#include <sqlite3.h>
#include "Users.h"

class Patient : public Users {
private:
    int id;
    ContactData data;
    std::string password;
    sqlite3* db;
    int rc;
    char *errMsg = 0;
    int option; // será nuestro std::cin para seleccionar en el menú
public:
    // constructor
    Patient(int id, const std::string& password, sqlite3* db);   
    void run() override; 
    void showMenu() override;
    void handleOption(int option);
    std::string getRole() const override;
    // solicitud de una cita
    // Appointment requestAppointment();
    // modificación y gestión de los datos personales
    void manageData();
    // historial de citas
    void showAppointments();
    // modificación/cancelación de una cita
    // Appointment modifyAppointment();
    // confirmación de la asistencia a una cita o en su defecto su ausencia
    void confirmAttendance();
    // patrón prototype ---
    std::shared_ptr<Users> clone(int id, const std::string& password) const;
};

#endif
