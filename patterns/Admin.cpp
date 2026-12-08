#include "Admin.h"
#include "AddDoctorCommand.h"
#include "HospitalScheduleCommand.h"
#include "ShowDoctorsCommand.h"
#include <iostream>
#include <thread>

// constructor
Admin::Admin(int id, const std::string& password, sqlite3* db) : Users(id, password), db(db), rc(0), option(0) {}

std::shared_ptr<Users> Admin::clone(int id, const std::string& password) const {
    return std::make_shared<Admin>(id, password, this->db);
}

// Configuración de comandos
void Admin::setupCommands() {
    // Asignar cada comando a su opción del menú
    commands[1] = std::make_shared<AddDoctorCommand>(this);
    commands[2] = std::make_shared<HospitalScheduleCommand>(this);
    commands[3] = std::make_shared<ShowDoctorsCommand>(this);
}

// Método público para inicializar comandos
void Admin::initializeCommands() {
    setupCommands();
}

void Admin::run() {
    initializeCommands();
    while (option != 5) { // protección de la entrada
        showMenu(); // cout del menú
        std::cin >> option; // lectura por terminal
        handleOption(option); // llamada a la función que deriva a un switch para cada caso
    }
}

void Admin::showMenu() {
    std::cout << "\n------------------------------------- \n\n"
    << "\033[1;38;5;11m"
    << "MENÚ ADMINISTRADOR\n"
    << "Seleccione una opción:\n"
    << "1. Crear doctor\n"
    << "2. Asignar agenda\n"
    << "3. Ver lista doctores\n"
    << "4. Ver lista citas\n"
    << "5. Cerrar sesión\n"
    << "\033[0m"
    << "\n------------------------------------- \n\n";
}

void Admin::handleOption(int option) {
    if (option == 5) {
        std::cout << "Cerrando sesión... Regresando al menú principal \n";
        return;
    }
    else if(option == 4){
        std::cout << "Mostrando citas...\n";
        return;
    } 
    else if(option > 5) {
        std::cout << "Opción no válida. Intente de nuevo.\n";
    }
    else{
        commands.at(option)->execute();
    }
}

std::string Admin::getRole() const {
    return "admin";
}

void Admin::addDoctor() {
    std::cout << "Dando de alta un médico...\n";
    std::string enter, username, password;
    std::getline(std::cin, enter);
    std::cout << "Introduzca su usuario: ";
    std::getline(std::cin, username);
    std::cout << "Introduzca su contraseña: ";
    std::getline(std::cin, password);
    std::string role = "doctor";
    // Preparación de la sentencia:
    const char* sql = "INSERT INTO USER (USERNAME, PASSWORD, ROLE) VALUES (?, ?, 'doctor');";
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        throw std::runtime_error("Database error.");
    }
    // Enlazar los valores:
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    // Ejecutar la sentencia:
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Error al insertar datos: " << sqlite3_errmsg(db) << std::endl;
    } 
    else { std::cout << "Datos insertados correctamente.\n"; }
    sqlite3_finalize(stmt);
}

void Admin::showDoctors() {
    std::cout << "Listado de doctores: \n";
    // Preparación de la sentencia:
    const char* sql = "SELECT ID, USERNAME FROM USER WHERE ROLE = ?;";
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al preparar la consulta: " << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        throw std::runtime_error("Database error.");
    }
    // Añadimos doctor directamente
    sqlite3_bind_text(stmt, 1, "doctor", -1, SQLITE_TRANSIENT);
    // Comenzamos la impresión del listado:
    bool any = false;
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        any = true;
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* username = sqlite3_column_text(stmt, 1);
        std::cout << "[" << id << "] - Usuario: " << username << "\n";
    }
    if(!any) {
        std::cout << "No hay doctores registrados.\n";
    }
    if(rc != SQLITE_DONE) {
        std::cerr << "Error al leer resultados (showDoctors): " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);
    std::cout << "\nEspere 2 segundos... \n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

void Admin::showAppointments() {
    std::cout << "Mostrando citas...\n";
}

void Admin::hospitalSchedule() {
    std::cout << "Accediendo a la agenda hospitalaria...\n";
    std::string enter, username;
    std::getline(std::cin, enter);
    // pedimos el username del doctor:
    std::cout << "Introduce el usuario del doctor al que desea asignar una franja horaria: ";
    std::getline(std::cin, username);

    // validar que exista el doctor con ese username
    const char* checkSql = "SELECT ID FROM USER WHERE USERNAME = ? AND ROLE = 'doctor';";
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, checkSql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al preparar validación (hospitalSchedule): " << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        throw std::runtime_error("Database error.");
    }
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    int doctorId = -1; // para sacar el id
    if ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        doctorId = sqlite3_column_int(stmt, 0);
    }
    else {
        std::cout << "No existe un doctor con usuario = " << username << " o no es doctor.\n";
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        throw std::runtime_error("Database error.");
    }
    sqlite3_finalize(stmt);

    // asegurar la existencia de la tabla SCHEDULE
    std::string createScheduleSql = "CREATE TABLE IF NOT EXISTS SCHEDULE ("
                                    "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                                    "ID_DOCTOR INTEGER NOT NULL, "
                                    "START TEXT NOT NULL, "
                                    "END TEXT NOT NULL, "
                                    // "USERNAME_DOCTOR TEXT NOT NULL, "
                                    "FOREIGN KEY(ID_DOCTOR) REFERENCES USER(ID));";
    int exit = sqlite3_exec(db, createScheduleSql.c_str(), NULL, 0, &errMsg);
    if (exit != SQLITE_OK) {
        std::cerr << "Error al crear la tabla SCHEDULE: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    // pedir start y end
    std::string start, end;
    std::cout << "Introduce la hora de inicio: ";
    std::getline(std::cin, start);
    std::cout << "Introduce la hora de fin: ";
    std::getline(std::cin, end);

    // insertar la franja en la tabla:
    const char* insertSql = "INSERT INTO SCHEDULE (ID_DOCTOR, START, END) VALUES (?, ?, ?);";
    rc = sqlite3_prepare_v2(db, insertSql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        throw std::runtime_error("Database error.");
    }
    // Enlazar los valores:
    sqlite3_bind_int(stmt, 1, doctorId);
    sqlite3_bind_text(stmt, 2, start.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, end.c_str(), -1, SQLITE_TRANSIENT);
    // Comprobación de la sentencia:
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Error al insertar franja en SCHEDULE: " << sqlite3_errmsg(db) << "\n";
    } 
    else { std::cout << "Franja horaria asignada correctamente al doctor ID " << doctorId << ".\n"; }
    sqlite3_finalize(stmt);
}

/*
Para proteger la entrada para que sea un string concreto (no implementado por el momento, quizás en el futuro):
#include <regex>

bool validarFechaHora(const std::string& input) {
    // Formato: dd-mm-aaaa hh:mm
    const std::regex formato(
        R"(^\d{2}-\d{2}-\d{4} \d{2}:\d{2}$)"
    );
    return std::regex_match(input, formato);
}

*/