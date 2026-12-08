#include "AssistantRobot.h"
#include <iostream>
#include <thread>
#include <chrono>

// constructor
AssistantRobot::AssistantRobot(int id, std::string name, std::string status)
    : id(id), name(name), status(status) {
    std::cout << "Robot asistente " << name << " creado con ID: " << id << "\n";
    activity = std::chrono::steady_clock::now();
}

// MÉTODOS SIMPLES ----------------------------------------------------------
std::string AssistantRobot::getPatientId() {
    std::cout << "Obteniendo ID del paciente...\n";
    // getIdPaciente();
    return "idPaciente";
}

std::string AssistantRobot::getAppointmentId() {
    std::cout << "Obteniendo ID de la cita...\n";
    return "appointmentId";
}

void AssistantRobot::printTicket() {
    std::cout << "Imprimiendo ticket...\n";
}

std::string AssistantRobot::getStatus(){
    return status;
}

int AssistantRobot::getId(){
    return id;
}

std::string AssistantRobot::getName(){
    return name;
}

std::chrono::steady_clock::time_point AssistantRobot::getActivity(){
    std::lock_guard<std::mutex> lock(mtx);
    return activity;
}

// MÉTODOS AVANZADOS ---------------------------------------------------------------------------------------------------
// Simula el acompañamiento del robot durante "x" segundos, definidos en la variable "segundos"
void AssistantRobot::guidePatient(int seconds) {
    // hilo alternativo para no bloquear la función principal
    // para que aparezca el acompañamiento antes del menú, usaremos el rojo por claridad visual para diferenciar estos mensajes del hilo principal
    std::cout << "\033[1;38;5;196m" << name << "[" << id << "] acompañando por " << seconds << " segundos" << "\033[0m" << "\n";
    std::thread([this, seconds](){
        {
            std::lock_guard<std::mutex> lock(mtx); // protege el acceso al estado con mutex
            status = "assisting";
        }
        std::this_thread::sleep_for(std::chrono::seconds(seconds)); // simulación del acompañamiento
        {
            std::lock_guard<std::mutex> lock(mtx); // protege el acceso al estado para cambiar el estado
            status = "available";
            activity = std::chrono::steady_clock::now(); // refrescamos el tiempo
            std::cout << "\033[1;38;5;196m" << name << "[" << id << "] finalizó el acompañamiento" << "\033[0m" << "\n";
        }
    }).detach(); // hilo separado, no bloquea
}

// SOBRECARGA --------------------------------------------------------

// comparación para obtener el robot más antiguo (robotWithMostTime)
bool AssistantRobot::operator<(const AssistantRobot& other) const {
    return activity < other.activity;
}

// salida para la impresión de los robots
std::ostream& operator<<(std::ostream& output, const AssistantRobot& robot) {
    // Calculamos el tiempo transcurrido desde la última actividad
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - robot.activity).count();
    output << "Nombre: " << robot.name << "\t - ID: " << robot.id << "\t - Estado: " << robot.status;
    if(robot.status == "available"){ 
        output << "\t - Tiempo libre: " << elapsed << " s";
    }
    return output;
}
