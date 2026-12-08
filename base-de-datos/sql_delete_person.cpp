#include <iostream>
#include <sqlite3.h>

int main() {
    sqlite3* db; // atributo de una clase
    // inserta datos sobre una tabla existente
    int rc;
    char *errMsg = 0;

    // Abrir la base de datos: EN EL CONSTRUCTOR!!!!!!
    rc = sqlite3_open("mi_base_de_datos.db", &db);
    if (rc) {
        std::cerr << "No se pudo abrir la base de datos: " << sqlite3_errmsg(db) << std::endl;
        return 1;
    }

    // IMPORTANTE: Activar las foreign keys en SQLite (están desactivadas por defecto)
    std::string enableFK = "PRAGMA foreign_keys = ON;";
    char* mensajeError;
    rc = sqlite3_exec(db, enableFK.c_str(), NULL, 0, &mensajeError);

    if (rc != SQLITE_OK) {
        std::cerr << "Error al activar foreign keys: " << mensajeError << std::endl;
        sqlite3_free(mensajeError);
    }

    // Primero, mostrar las personas disponibles
    std::cout << "=== PERSONAS DISPONIBLES ===" << std::endl;
    const char* sqlSelect = "SELECT ID, NOMBRE, EDAD FROM PERSONAS;";
    sqlite3_stmt* stmtSelect;

    rc = sqlite3_prepare_v2(db, sqlSelect, -1, &stmtSelect, NULL);
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmtSelect) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmtSelect, 0);
            const unsigned char* nombre = sqlite3_column_text(stmtSelect, 1);
            int edad = sqlite3_column_int(stmtSelect, 2);
            std::cout << "ID: " << id << " - " << nombre << " (" << edad << " años)" << std::endl;
        }
        sqlite3_finalize(stmtSelect);
    }
    std::cout << "============================\n" << std::endl;

    int persona_id;
        
    std::cout << "Introduce el id de la persona: ";
    std::cin >> persona_id;

    // Sentencia preparada con parámetros
    const char* sql = "DELETE FROM PERSONAS WHERE ID = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return 1;
    }
    // Enlazar los valores
    sqlite3_bind_int(stmt, 1, persona_id);
   
    // Ejecutar
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "Error: " << sqlite3_errmsg(db) << std::endl;
    } 

    // Liberar
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}
