// Práctica realizada por Manuel Martínez Arranz (manuelma) con correo m.martineza.2024@alumnos.urjc.es en 2025

// INCLUDES ---------------------------------------------------------------
#include <iostream>
#include <queue> // debido a lo que queremos usar la más sensata es la cola
#include <thread> // hilos de C++
#include <memory>
#include <chrono>

// ARCHIVOS .H -------------------------------------------------------------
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
    // ver clase System para más profundidad! Usamos System para crear una claridad visual!
    System hospitalSystem;
    hospitalSystem.run(); // corre el menú principal
    return 0;
}