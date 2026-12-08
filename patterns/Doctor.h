#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <memory>
#include <sqlite3.h>
#include "Users.h"

class Doctor : public Users {
private:
    int id;
    // estructura con los datos importantes: se encuentra en "ContactData.h"
    ContactData data; 
    std::string password;
    std::string specialty;
    // relación 1-1 con la clase Agenda
    // std::unique_ptr<Schedule> doctorAgenda; 
    sqlite3* db;
    int rc;
    char *errMsg = 0;
    int option; // será nuestro std::cin para seleccionar en el menú
public:
    // constructor: inicializa el id, los datos personales y la especialidad
    Doctor(int id, const std::string& password, sqlite3* db);
    void run() override;
    void showMenu() override;
    void handleOption(int option);
    std::string getRole() const override;
    // muestra el horario/agenda médica: deberá mostrar horas y lugar de atención
    void modifySchedule(); 
    // método get para su modificación/posibles usos
    std::string getAgenda(); 
    // permite registrar la asistencia del paciente a la cita médica
    void registerAttendance();
    // permite añadir notas de consulta
    void writeConsultNotes();
    void showSchedule();
    // patrón prototype ---
    std::shared_ptr<Users> clone(int id, const std::string& password) const;
};

#endif
