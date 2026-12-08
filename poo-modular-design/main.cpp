// Práctica realizada por Manuel Martínez Arranz (manuelma) con correo m.martineza.2024@alumnos.urjc.es en octubre 2025

#include <iostream>

// referencia a los archivos .h
#include "SpeakerActuator.h"
#include "ScreenActuator.h"
#include "Admin.h"
#include "Schedule.h"
#include "Appointment.h"
#include "Developer.h"
#include "Doctor.h"
#include "Patient.h"
#include "AssistantRobot.h"
#include "LIDARSensor.h"
#include "LineSensor.h"
#include "UltrasonicSensor.h"
#include "NotificationSystem.h"
#include "System.h"
#include "ContactData.h"

// FUNCIÓN PRINCIPAL -----------------------------------------------------------
int main() {
    std::cout << "SISTEMA HOSPITALARIO HOSPITAL MANUEL MARTÍNEZ \n";

    std::cout << "\nDESARROLLADOR ----------------------\n";
    Developer dev("id", "dev-correo@hospital.com", "password");
    dev.addAdmin();
    dev.registerUser();

    std::cout << "\nADMINISTRADOR ----------------------\n";
    ContactData adminData = {"Manuel Martínez Arranz", "admin-manuel@hospital.com", "09-06-2006"};
    Admin admin("static", adminData, "password");
    admin.registerUser();
    admin.addDoctor();
    admin.manageAppointments();
    admin.hospitalSchedule();

    std::cout << "\nMÉDICO ----------------------\n";
    ContactData docData = {"Dr. Manuel", "medico-manuel@hospital.com", "09-06-2006"};
    Doctor doctor("id", docData, "password", "Médico de familia");
    doctor.registerUser();
    doctor.showSchedule();
    doctor.getAgenda();
    doctor.registerAttendance();
    doctor.writeConsultNotes();

    std::cout << "\nPACIENTE ----------------------\n";
    ContactData pacData = {"Paula Remartínez", "paciente-paula@hospital.com", "23-08-2006"};
    Patient paciente("id", pacData, "password");
    paciente.registerUser();
    paciente.requestAppointment();
    paciente.manageData();
    paciente.appointmentHistory();
    paciente.modifyAppointment();
    paciente.confirmAttendance();

    std::cout << "\nROBOT ASISTENTE ---------------------- \n";
    AssistantRobot robot("id", escorting);
    robot.printTicket();
    robot.guidePatient();
    robot.getAppointmentId();
    robot.getPatientId();

    std::cout << "\nSENSORES ---------------------- \n";
    LIDARSensor lidar("lidar", "id");
    lidar.scanEnvironment();

    LineSensor line("linear", "id");
    line.followLine();

    UltrasonicSensor ultra("ultrasonic", "id");
    ultra.detectObstacle();

    std::cout << "\nACTUADORES ---------------------- \n";
    SpeakerActuator speaker("speaker", "id");
    speaker.sendInformation();

    ScreenActuator screen("screen", "id");
    screen.displayVoice();

    std::cout << "\nCITA ----------------------\n";
    AppointmentInfo citaInfo = {"Sala 3", "26-10-2025", "10:00"};
    Appointment cita("id", citaInfo, scheduled);
    cita.showId();
    cita.showInfo();

    std::cout << "\nAGENDA ----------------------\n";
    TimeData t = {9, 30, 0};
    Schedule schedule(t, "Diaria");
    schedule.viewSchedule();

    std::cout << "\nSISTEMA DE NOTIFICACIONES ----------------------\n";
    NotificationInfo notifInfo = {"Hospital Central", "26-10-2025", "09:00"};
    NotificationSystem notif("id", notifInfo, reminder, "Recordatorio de cita médica");
    notif.sendNotification();

    return 0;
}
