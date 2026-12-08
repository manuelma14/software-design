/**
 * @file System.h
 * @brief Declaración de la clase System, que se encarga de gestionar el flujo principal del
 * sistema hospitalario, incluyendo el registro de usuarios, inicio de sesión, listado de usuarios,
 * asignación de robots asistentes y conexión con la base de datos del sistema hospitalario.
 *
 * Incluye documentación sobre el manejo de errores mediante excepciones (basado en std::runtime_error).
 * @author Manuel Martínez
 * @date 12-2025
 */

#ifndef SYSTEM_H
#define SYSTEM_H

#include <iostream>
#include <memory>
#include <queue>
#include <sqlite3.h>

#include "Doctor.h"
#include "Patient.h"
#include "Admin.h"
#include "Appointment.h"
#include "Developer.h"
#include "AssistantRobot.h"
#include "Errors.h"

/**
 * \brief Clase principal del sistema hospitalario.
 *
 * Gestiona la interacción con los usuarios, maneja y visualiza el menú principal,
 * modifica la base de datos y se encarga de la asignación de robots asistentes.
 *
 * Mantiene una conexión abierta con la base de datos durante toda la ejecución.
 *
 * \note Manejo de errores:
 * - DatabaseError: errores de SQLite3 en apertura, consultas o inserciones.
 * - InvalidCredentialsError: inicio de sesión con credenciales no válidas.
 */
class System {
private:
    /**
     * \brief Puntero a un desarrollador
     */
    std::unique_ptr<Developer> developer;

    /**
     * \brief Array de doctores
     */
    std::unique_ptr<Doctor[]> doctors;

    /**
     * \brief Array de pacientes
     */
    std::unique_ptr<Patient[]> patients;

    /**
     * \brief Array de administradores
     */
    std::unique_ptr<Admin[]> admins;

    /**
     * \brief Array de citas médicas
     */
    std::unique_ptr<Appointment[]> appointments;

    /**
     * \brief Robot asistente 1
     */
    AssistantRobot neko;

    /**
     * \brief Robot asistente 2
     */
    AssistantRobot trueno;

    /**
     * \brief Robot asistente 3
     */
    AssistantRobot nevado;

    /**
     * \brief Cola FIFO de robots asistentes
     */
    std::queue<AssistantRobot*> queueRobot;

    /**
     * \brief Opción seleccionada en el menú principal
     */
    int option;

    /**
     * \brief Conexión activa con SQLite3
     */
    sqlite3* db;

    /**
     * \brief Código de retorno de operaciones SQLite
     */
    int rc;

    /**
     * \brief Mensaje temporal de error generado por SQLite
     */
    char* errMsg = 0;

    /**
     * \brief Objeto polimórfico del usuario que ha iniciado sesión
     */
    std::unique_ptr<Users> user;

    // ---------------- FUNCIONES INTERNAS ----------------
    /**
     * \brief Muestra el menú principal del sistema
     */
    void showMenu();

    /**
     * \brief Gestiona la opción seleccionada por el usuario
     *
     * \param option Opción seleccionada desde el menú
     */
    void handleOption(int option);

    /**
     * \brief Asigna el robot asistente disponible con mayor tiempo libre
     */
    void assignRobot();

    /**
     * \brief Registra un nuevo usuario en la base de datos
     *
     * Solicita datos por consola y realiza la inserción mediante prepared statements.
     *
     * \throws DatabaseError Si falla la preparación o ejecución de la sentencia SQL
     */
    void registerUser();

    /**
     * \brief Inicia sesión verificando usuario y contraseña
     *
     * Crea dinámicamente un objeto del tipo correspondiente (Doctor, Patient o Admin)
     * si la autenticación es correcta.
     *
     * \throws DatabaseError Si falla la consulta SQL
     * \throws InvalidCredentialsError Si las credenciales son incorrectas
     */
    void loginUser();

    /**
     * \brief Muestra todos los usuarios registrados en la base de datos
     *
     * \throws DatabaseError Si falla la consulta SQL
     */
    void listUsers();

public:
    /**
     * \brief Constructor de la clase System
     *
     * Inicializa los robots, la cola FIFO y abre la base de datos.
     *
     * \throws DatabaseError Si SQLite no puede abrir la base de datos
     */
    System();

    /**
     * \brief Ejecuta el bucle principal del sistema
     *
     * Contiene el bloque try-catch que captura:
     * - DatabaseError: errores relativos a la base de datos
     * - InvalidCredentialsError: errores de login
     * - std::exception: errores generales no contemplados
     *
     * Permite que el sistema continúe operando sin abortar ante fallos.
     */
    void run();
};

#endif // SYSTEM_H
