#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <memory>
#include "Appointment.h"
#include "ContactData.h"

class Patient {
private:
    std::string patientId;
    ContactData data;
    std::string password;
    std::unique_ptr<Appointment[]> appointments; // relación 1-N
public:
    // constructor
    Patient(std::string id, ContactData data, std::string password);    
    // registro
    void registerUser();
    // solicitud de una cita
    Appointment requestAppointment();
    // modificación y gestión de los datos personales
    void manageData();
    // historial de citas
    void appointmentHistory();
    // modificación/cancelación de una cita
    Appointment modifyAppointment();
    // confirmación de la asistencia a una cita o en su defecto su ausencia
    void confirmAttendance();
};

#endif
