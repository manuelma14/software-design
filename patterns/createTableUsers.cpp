#include <iostream>
#include <sqlite3.h>

int main() {
    // Datos necesarios!
    sqlite3* db;
    int exit = 0;
    char* errorMsg;

    // 1. ABRIR LA BASE DE DATOS
    if((exit = sqlite3_open("appointment_system.db", &db))){
        std::cerr << "No se pudo abrir la base de datos: " << sqlite3_errmsg(db) << "\n";
        return -1;
    } 
    else { std::cout << "Base de datos abierta correctamente.\n"; }
    
    // 2. ACTIVACIÓN FOREIGN KEYS
    std::string enableFK = "PRAGMA foreign_keys = ON;";
    if ((exit = sqlite3_exec(db, enableFK.c_str(), NULL, 0, &errorMsg)) != SQLITE_OK) {
        std::cerr << "Error al activar foreign keys: " << errorMsg << "\n";
        sqlite3_free(errorMsg);
    }

    // 3. CREACIÓN DE LA TABLA USER
    /*
    columna     tipo de dato        restricciones
    id          int                 primary key autoincrement
    username    text                not null unique
    password    text                not null
    role        text                not null                    --> limitación opcional: doctor, patient, admin
    */
    std::string sqlUsers =  "CREATE TABLE IF NOT EXISTS USER("
                            "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                            "USERNAME TEXT NOT NULL UNIQUE, "
                            "PASSWORD TEXT NOT NULL, "
                            "ROLE TEXT NOT NULL CHECK(ROLE IN ('admin', 'doctor', 'patient')));";
    if ((exit = sqlite3_exec(db, sqlUsers.c_str(), NULL, 0, &errorMsg)) != SQLITE_OK) {
        std::cerr << "Error al crear la tabla USER: " << errorMsg << "\n";
        sqlite3_free(errorMsg);
    } 
    else { std::cout << "Tabla USER creada correctamente.\n"; }

    // 4. CERRAMOS LA BASE DE DATOS
    sqlite3_close(db);
    return 0;
}
