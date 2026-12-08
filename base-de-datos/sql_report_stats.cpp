#include <iostream>
#include <sqlite3.h>

int main() {
    sqlite3* db;
    int exit = 0;

    exit = sqlite3_open("mi_base_de_datos.db", &db);

    if (exit) {
        std::cerr << "No se pudo abrir la base de datos: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    } else {
        std::cout << "Base de datos abierta correctamente." << std::endl;
    }

    // IMPORTANTE: Activar las foreign keys en SQLite (están desactivadas por defecto)
    std::string enableFK = "PRAGMA foreign_keys = ON;";
    char* mensajeError;
    exit = sqlite3_exec(db, enableFK.c_str(), NULL, 0, &mensajeError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error al activar foreign keys: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    }

    const char* sql = "SELECT PERSONAS.NOMBRE, COUNT(PEDIDOS.ID) AS total "
                    "FROM PERSONAS "
                    "LEFT JOIN PEDIDOS ON PERSONAS.ID = PEDIDOS.PERSONA_ID "
                    "GROUP BY PERSONAS.ID;";
    sqlite3_stmt* stmt;

    if(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK){
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return 1;
    }

    while(sqlite3_step(stmt) == SQLITE_ROW){
        std::string nombre = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        int total = sqlite3_column_int(stmt, 1);
        std::cout << nombre << " - " << total << " pedidos \n";
    }
    sqlite3_finalize(stmt);
    // Cerrar la base de datos
    sqlite3_close(db);

    return 0;
}