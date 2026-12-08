#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <memory>
#include "NotificationSystem.h"

// agrupación de información en un solo lugar
struct AppointmentInfo {
    std::string place;
    std::string date;
    std::string time;
};

// uso de un enumerador para limitar el numero de arrays
enum AppointmentStatus {
    scheduled,
    confirmed,
    attended,
    cancelled,
    absent
};

class Appointment {
private:
    std::string appointmentId;
    AppointmentInfo info;
    AppointmentStatus status;
    std::unique_ptr<NotificationSystem[]> notifications; // relación 1-N
public:
    Appointment(); // método temporal para la compilación
    // constructor
    Appointment(std::string id, AppointmentInfo info, AppointmentStatus status);
    void showId();
    void showInfo();
    AppointmentStatus getStatus();
};

#endif
