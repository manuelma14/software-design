#include <iostream>
#include <sqlite3.h>

int main() {
    sqlite3* db;
    int exit = 0;

    // Abrir la base de datos (si no existe, la crea)
    exit = sqlite3_open("mi_base_de_datos.db", &db);

    if (exit) {
        std::cerr << "No se pudo abrir la base de datos: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    } else {
        std::cout << "Base de datos abierta correctamente." << std::endl;
    }

    std::string enableFK = "PRAGMA foreign_keys = ON;";
    char* mensajeError;
    exit = sqlite3_exec(db, enableFK.c_str(), NULL, 0, &mensajeError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error al activar foreign keys: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    }

    // datos a solicitar:
    std::string calle, ciudad;
    int persona_id;

    std::cout << "Calle: ";
    std::getline(std::cin, calle);

    std::cout << "Ciudad: ";
    std::getline(std::cin, ciudad);

    std::cout << "Id: ";
    std::cin >> persona_id;
    std::cin.ignore();

    const char* sql = "INSERT INTO DIRECCIONES (CALLE, CIUDAD, PERSONA_ID) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;

    if(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK){
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return 1;
    }
    
    sqlite3_bind_text(stmt, 1, calle.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, ciudad.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, persona_id);

    if(sqlite3_step(stmt) != SQLITE_DONE){
        std::cerr << "Error al insertar dirección: " << sqlite3_errmsg(db) << std::endl;
        if (std::string(sqlite3_errmsg(db)).find("FOREIGN KEY") != std::string::npos) {
            std::cerr << "La persona con ID " << persona_id << " no existe." << std::endl;
        }
    } 
    else {
        std::cout << "Dirección insertada correctamente.\n";
        std::cout << "ID de la dirección: " << sqlite3_last_insert_rowid(db) << std::endl;
    }   
    
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}