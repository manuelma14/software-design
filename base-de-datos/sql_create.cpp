#include <iostream>
#include <sqlite3.h>

// g++ sql_create.cpp -lsqlite3 -o main

int main() {
    sqlite3* db;
    if (sqlite3_open("mi_base_de_datos.db", &db)) {
        std::cerr << "No se pudo abrir la base de datos: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    } 
    else {
        std::cout << "Base de datos abierta correctamente." << std::endl;
    }

    std::string enableFK = "PRAGMA foreign_keys = ON;";
    char* mensajeError;
    if (sqlite3_exec(db, enableFK.c_str(), NULL, 0, &mensajeError) != SQLITE_OK) {
        std::cerr << "Error al activar foreign keys: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    }

    // Crear la tabla PERSONAS
    std::string sqlPersonas = "CREATE TABLE IF NOT EXISTS PERSONAS("
                              "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                              "NOMBRE TEXT NOT NULL, "
                              "EDAD INT NOT NULL);";

    if (sqlite3_exec(db, sqlPersonas.c_str(), NULL, 0, &mensajeError) != SQLITE_OK) {
        std::cerr << "Error al crear la tabla PERSONAS: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    } else {
        std::cout << "Tabla PERSONAS creada correctamente." << std::endl;
    }

    // Crear una nueva tabla PEDIDOS con Foreign Key a PERSONAS
    std::string sqlPedidos = "CREATE TABLE IF NOT EXISTS PEDIDOS("
                             "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                             "DESCRIPCION TEXT NOT NULL, "
                             "PRECIO REAL NOT NULL, "
                             "PERSONA_ID INTEGER NOT NULL, "
                             "FOREIGN KEY (PERSONA_ID) REFERENCES PERSONAS(ID) "
                             "ON DELETE CASCADE " // eliminación de fk si se ha eliminado el id correspondiente
                             "ON UPDATE CASCADE);"; // si hay cambios del id (movimientos o asi)

    if (sqlite3_exec(db, sqlPedidos.c_str(), NULL, 0, &mensajeError) != SQLITE_OK) {
        std::cerr << "Error al crear la tabla PEDIDOS: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    } else {
        std::cout << "Tabla PEDIDOS creada correctamente con Foreign Key a PERSONAS." << std::endl;
    }

    // Crear una nueva tabla DIRECCIONES con Foreign Key a PERSONAS
    std::string sqlDirecciones = "CREATE TABLE IF NOT EXISTS DIRECCIONES("
                             "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                             "CALLE TEXT NOT NULL, "
                             "CIUDAD TEXT NOT NULL, "
                             "PERSONA_ID INTEGER NOT NULL, "
                             "FOREIGN KEY (PERSONA_ID) REFERENCES PERSONAS(ID) "
                             "ON DELETE SET NULL);"; 
    
    if (sqlite3_exec(db, sqlDirecciones.c_str(), NULL, 0, &mensajeError) != SQLITE_OK) {
        std::cerr << "Error al crear la tabla DIRECCIONES: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    } else {
        std::cout << "Tabla DIRECCIONES creada correctamente con Foreign Key a PERSONAS." << std::endl;
    }

    // Cerrar la base de datos
    sqlite3_close(db);

    return 0;
}