#include "Doctor.h"
#include <iostream>

// constructor de la clase
Doctor::Doctor(int id, const std::string& password, sqlite3* db) : Users(id, password), db(db), rc(0), option(0) {}

std::shared_ptr<Users> Doctor::clone(int id, const std::string& password) const {
    return std::make_shared<Doctor>(id, password, this->db);
}

void Doctor::run(){
    while (option != 5) { // protección de la entrada
        showMenu(); // cout del menú
        std::cin >> option; // lectura por terminal
        handleOption(option); // llamada a la función que deriva a un switch para cada caso
    }
}

void Doctor::showMenu() {
    std::cout << "\n------------------------------------- \n\n"
    << "\033[1;38;5;33m"
    << "MENÚ DOCTOR\n"
    << "Seleccione una opción:\n"
    << "1. Confirmar asistencia\n"
    << "2. Modificar agenda\n"
    << "3. Añadir notas de cita\n"
    << "4. Mostrar agenda\n"
    << "5. Cerrar sesión\n"
    << "\033[0m"
    << "\n------------------------------------- \n\n";
}

void Doctor::handleOption(int option) {
    switch (option) {
        case 1:
            registerAttendance();
            break;
        case 2:
            modifySchedule();
            break;
        case 3:
            writeConsultNotes(); // derivamos a la función que asigna un robot al paciente
            break;
        case 4:
            showSchedule();
            break;
        case 5:
            std::cout << "Cerrando sesión... Regresando al menú prinicipal \n";
            break;
        default:
            std::cout << "Opción no válida. Intente de nuevo.\n"; // vuelve a derivar al menú y luego al cin
            break;
    }
}

std::string Doctor::getRole() const {
    return "doctor";
}

void Doctor::modifySchedule() {
    std::cout << "Mostrando horario médico...\n";
    // aún no sé muy bien como hacerlo
}

std::string Doctor::getAgenda() {
    std::cout << "Obteniendo agenda médica...\n";
    return "Agenda Médica";
    // return agenda.get();
}

void Doctor::registerAttendance() {
    std::cout << "Registrando asistencia...\n";
    /* 
    Seleccione una opción:
        1. El paciente asistió
        2. El paciente no asistió
        ...
    */
}

void Doctor::writeConsultNotes() {
    std::cout << "Agregando notas de consulta...\n";
    // deberá poder añadir notas sobre la consulta mediante un std::cin
}

void Doctor::showSchedule(){
    std::cout << "Mostrando su agenda...\n";
}
