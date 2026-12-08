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

    const char* sql = "SELECT PEDIDOS.ID, DESCRIPCION, PRECIO, PERSONAS.NOMBRE "
                    "FROM PEDIDOS "
                    "JOIN PERSONAS ON PERSONAS.ID = PEDIDOS.PERSONA_ID";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* descripcion = sqlite3_column_text(stmt, 1);
            int precio = sqlite3_column_double(stmt, 2);
            const unsigned char* nombre = sqlite3_column_text(stmt, 3);
            std::cout << "ID: " << id << " - realizada por: " << nombre << " - descripción: " << descripcion << " -precio: " << precio << std::endl;
        }
        sqlite3_finalize(stmt);
    }
    
    sqlite3_close(db);

    return 0;
}