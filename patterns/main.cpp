// Práctica realizada por Manuel Martínez Arranz (manuelma) con correo m.martineza.2024@alumnos.urjc.es en 2025

// INCLUDES ---------------------------------------------------------------
#include <iostream>
#include <queue> // debido a lo que queremos usar la más sensata es la cola
#include <thread> // hilos de C++
#include <memory>
#include <chrono>

// ARCHIVOS .H -------------------------------------------------------------
// #include "SpeakerActuator.h"
// #include "ScreenActuator.h"
#include "Admin.h"
// #include "Schedule.h"
// #include "Appointment.h"
// #include "Developer.h"
#include "Doctor.h"
#include "Patient.h"
#include "AssistantRobot.h"
// #include "LIDARSensor.h"
// #include "LineSensor.h"
// #include "UltrasonicSensor.h"
// #include "NotificationSystem.h"
#include "System.h"
#include "Users.h"
#include "Errors.h"

// FUNCIÓN PRINCIPAL -----------------------------------------------------------
int main() {
    // ver clase System para más profundidad! Usamos System para crear una claridad visual!
    System* hospitalSystem = System::getSystem(); // patrón Singlenton
    hospitalSystem->run(); // corre el menú principal
    return 0;
}

/*
DOCUMENTACIÓN COLORES:
https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797
*/