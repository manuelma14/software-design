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
#include "AssistantRobot.h"
#include "Errors.h"
#include "UsersManager.h"
#include "Users.h"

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
    std::shared_ptr<Users> user;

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

    // ------- SINGLENTON -----
    /**
     * \brief Única instancia posible mediante patrón Singlenton
    */
    static System* singleSystem;

protected:
    /**
     * \brief Constructor de la clase System siguiendo el patrón Singlenton
     *
     * Inicializa los robots, la cola FIFO y abre la base de datos.
     *
     * \throws DatabaseError Si SQLite no puede abrir la base de datos
     */
    System();

public:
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
    
    // ----- SINGLENTON -----
    
    /**
     * \brief Devuelve la instancia del System
    */
    static System* getSystem();
    
    /**
     * \brief No permite que sea clonable
     *
     * \param otherSystem Es la instancia de otro sistema que se trata de duplicar
    */
    System (System &otherSystem) = delete; // no puede ser clonable
    
    /**
     * \brief No permite que sea asignable
     *
     * \param System Es la instancia de otro sistema que se trata de asignar sobre otro
    */
    void operator= (const System&) = delete; // no asignable

};

#endif // SYSTEM_H
