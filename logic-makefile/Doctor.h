#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <memory>
#include "ContactData.h"
#include "Schedule.h"

class Doctor {
private:
    std::string doctorId;
    // estructura con los datos importantes: se encuentra en "ContactData.h"
    ContactData data; 
    std::string password;
    std::string specialty;
    // relación 1-1 con la clase Agenda
    std::unique_ptr<Schedule> doctorAgenda; 
public:
    // constructor: inicializa el id, los datos personales y la especialidad
    Doctor(std::string id, ContactData data, std::string password, std::string specialty);
    // registro del médico --> proximamente buscaremos unificar el registro en "System"
    void registerUser(); 
    // muestra el horario/agenda médica: deberá mostrar horas y lugar de atención
    void showSchedule(); 
    // método get para su modificación/posibles usos
    std::string getAgenda(); 
    // permite registrar la asistencia del paciente a la cita médica
    void registerAttendance();
    // permite añadir notas de consulta
    void writeConsultNotes();
};

#endif
