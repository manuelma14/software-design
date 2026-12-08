#ifndef SYSTEM_H
#define SYSTEM_H

#include <iostream>
#include <memory>
#include <queue>

#include "Doctor.h"
#include "Patient.h"
#include "Admin.h"
#include "Appointment.h"
#include "Developer.h"
#include "AssistantRobot.h"

class System {
private:
    // RELACIONES UML
    std::unique_ptr<Developer> developer;
    std::unique_ptr<Doctor[]> doctors;
    std::unique_ptr<Patient[]> patients;
    std::unique_ptr<Admin[]> admins;
    std::unique_ptr<Appointment[]> appointments;
    
    // robots de nuestro sistema guardados como atributos para que no "desaparezcan" cuando acabe el constructor
    // los nombres de los robots serán mis gatitos
    AssistantRobot neko;
    AssistantRobot trueno;
    AssistantRobot nevado;
    
    // cola que almacena los punteros de los robots
    std::queue<AssistantRobot*> queueRobot;
    
    int option; // será nuestro std::cin para seleccionar en el menú

    // no es necesario que sean públicos ya que se realiza de manera interna en la propia clase
    void showMenu(); // muestra el menú
    void handleOption(int option); // selección de la opción mediante switch
    void assignRobot(); // asignación del robot
public:
    System(); 
    void run(); // bucle principal del sistema
    
    /* PROXIMAMENTE:
    void registerPatient(const ContactData& data, const std::string& password);
    void registerDoctor(const ContactData& data, const std::string& password, const std::string& specialty);
    void registerAdmin(const ContactData& data, const std::string& password);
    void createAppointment(const std::string& patientId, const std::string& doctorId, const AppointmentInfo& info);
    */
};

#endif
