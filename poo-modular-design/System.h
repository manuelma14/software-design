#ifndef SYSTEM_H
#define SYSTEM_H

#include <iostream>
#include <memory>
#include "Doctor.h"
#include "Patient.h"
#include "Admin.h"
#include "Appointment.h"
#include "Developer.h"

class System {
private:
    // RELACIONES UML
    std::unique_ptr<Developer> developer;
    std::unique_ptr<Doctor[]> doctors;
    std::unique_ptr<Patient[]> patients;
    std::unique_ptr<Admin[]> admins;
    std::unique_ptr<Appointment[]> appointments;

public:
    System();
    /* PROXIMAMENTE:
    void registerPatient(const ContactData& data, const std::string& password);
    void registerDoctor(const ContactData& data, const std::string& password, const std::string& specialty);
    void registerAdmin(const ContactData& data, const std::string& password);
    void createAppointment(const std::string& patientId, const std::string& doctorId, const AppointmentInfo& info);
    */
};

#endif
