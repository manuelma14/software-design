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

    std::string nombre;
    int edad;

    std::cout << "Introduce el nombre: ";
    std::getline(std::cin, nombre);

    std::cout << "Introduce la edad: ";
    std::cin >> edad;

    // Sentencia preparada con parámetros
    const char* sql = "INSERT INTO PERSONAS (NOMBRE, EDAD) VALUES (?, ?);";
    sqlite3_stmt* stmt;

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al preparar la sentencia: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return 1;
    }

    // Enlazar los valores
    sqlite3_bind_text(stmt, 1, nombre.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, edad);

    // Ejecutar
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Error al insertar datos: " << sqlite3_errmsg(db) << std::endl;
    } else {
        std::cout << "Datos insertados correctamente.\n";
    }

    // Liberar
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}
