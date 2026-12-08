#include "System.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <memory>

// PATRÓN SINGLENTON ----------------------------------------------
System* System::singleSystem = nullptr;
System* System::getSystem(){
    if(singleSystem == nullptr){
        singleSystem = new System();
    }
    else{
        std::cout << "Error: tratando de obtener otra instancia de un System del tipo Singlenton\n";
    }
    return singleSystem;
}

// Constructor que inicializa los robots y la option a 0 para evitar errores
System::System() : neko(1, "Nekito", "available"), trueno(2, "Trueno", "available"), nevado(3, "Nevado", "available"), option(0) {
    std::cout << "Sistema hospitalario inicializado.\n";
    // Guardamos punteros a los robots en la cola
    queueRobot.push(&neko);
    queueRobot.push(&trueno);
    queueRobot.push(&nevado);
    // ABRIMOS LA BASE DE DATOS EN EL CONSTRUCTOR, LA CERRAREMOS SOLO CUANDO ACABE EL PROGRAMA
    if (sqlite3_open("appointment_system.db", &db) != SQLITE_OK) {
        std::cerr << "No se pudo abrir la base de datos\n";
        throw DatabaseError("Database error: No se ha podido abrir la base de datos. " + 
            std::string(sqlite3_errmsg(db)));
    }
    /* error al quitar permisos:
    manuelma@f-l2009-pc36:~/Escritorio/DiseñoSoft/DS8/manuelma-P8$ ls -l ./appointment_system.db
    -rw-r--r-- 1 manuelma alumnos 20480 nov 25 18:38 ./appointment_system.db
    manuelma@f-l2009-pc36:~/Escritorio/DiseñoSoft/DS8/manuelma-P8$ chmod 000 ./appointment_system.db
    manuelma@f-l2009-pc36:~/Escritorio/DiseñoSoft/DS8/manuelma-P8$ make
    Creando base de datos...
    No se pudo abrir la base de datos: unable to open database file
    make: *** [Makefile:51: all] Error 255
    manuelma@f-l2009-pc36:~/Escritorio/DiseñoSoft/DS8/manuelma-P8$ ./main
    Robot asistente Nekito creado con ID: 1
    Robot asistente Trueno creado con ID: 2
    Robot asistente Nevado creado con ID: 3
    Sistema hospitalario inicializado.
    No se pudo abrir la base de datos
    terminate called after throwing an instance of 'DatabaseError'
    what():  Database error: No se ha podido abrir la base de datos. unable to open database file
    Abortado (`core' generado)
    */
    std::string enableFK = "PRAGMA foreign_keys = ON;";
    if ((rc = sqlite3_exec(db, enableFK.c_str(), NULL, 0, &errMsg)) != SQLITE_OK) {
        std::string msg = errMsg;
        sqlite3_free(errMsg);
        throw DatabaseError("Database error: No se han podido activar las FK. " + msg);
    }
    UsersManager::startPrototypes(db);
}

void System::run() {
    while (option != 5) { // protección de la entrada
        try{
            showMenu(); // cout del menú
            std::cin >> option; // lectura por terminal
            handleOption(option); // llamada a la función que deriva a un switch para cada caso
        }
        catch (const InvalidCredentialsError &e) {
            std::cerr << "Error de Login: " << e.what() << "\n";

        } 
        catch (const DatabaseError &e) {
            std::cerr << "Error de Base de Datos: " << e.what() << "\n";

        } 
        catch (const std::exception &e) {
            std::cerr << "Ocurrió un error inesperado: " << e.what() << "\n";
        }
    }
}

void System::showMenu() {
    std::cout << "\n------------------------------------- \n\n"
    << "\033[1;32m" // color verde para diferenciar de los demás mensajes enviados por terminal!
    << "SISTEMA HOSPITALARIO\n"
    << "Seleccione una opción:\n"
    << "1. Registrar nuevo usuario\n"
    << "2. Iniciar sesión\n"
    << "3. Listado de usuarios\n"
    << "4. Acompañamiento del robot\n"
    << "5. Salir\n"
    << "\033[0m"
    << "\n------------------------------------- \n\n";
}

void System::handleOption(int option) {
    switch (option) {
        case 1:
            registerUser();
            break;
        case 2:
            loginUser();
            break;
        case 3:
            listUsers();
            break;
        case 4:
            assignRobot(); // derivamos a la función que asigna un robot al paciente
            break;
        case 5:
            // CERRAMOS LA BASE DE DATOS
            sqlite3_close(db);
            db = nullptr;
            std::cout << "Saliendo del sistema hospitalario...\n"; // deriva al return 0 del main
            break;
        default:
            std::cout << "Opción no válida. Intente de nuevo.\n"; // vuelve a derivar al menú y luego al cin
            break;
    }
}

void System::registerUser(){
    // Datos que necesitamos!
    std::string enter, username, password, role;
    std::getline(std::cin, enter);
    std::cout << "Introduzca su usuario: ";
    std::getline(std::cin, username);
    std::cout << "Introduzca su contraseña: ";
    std::getline(std::cin, password);
    std::cout << "Introduzca su rol (admin, doctor, patient): ";
    std::getline(std::cin, role);

    // 1. Preparar la sentencia:
    const char* sql = "INSERT INTO USER (USERNAME, PASSWORD, ROLE) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;
    if ((rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL)) != SQLITE_OK) {
        throw DatabaseError("Database error: No se ha podido preparar la consulta. " +
            std::string(sqlite3_errmsg(db)));
    }

    // 2. Enlazar los valores:
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, role.c_str(), -1, SQLITE_TRANSIENT);

    // 3. Ejecutar la sentencia:
    if ((rc = sqlite3_step(stmt)) != SQLITE_DONE) {
        std::string msg = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw DatabaseError("Database error: Falló la inserción del usuario. " + msg);
    } 
    else { std::cout << "Datos insertados correctamente.\n"; }
    sqlite3_finalize(stmt);
}

void System::loginUser(){ 
    // Datos que necesitamos!
    std::string enter, username, password;
    std::getline(std::cin, enter);
    std::cout << "Introduzca su usuario: ";
    std::getline(std::cin, username);
    // con el código ANSI hacemos que no se vea la contraseña introducida. Se puede ver el repo donde se ha extraido la info en el main.cpp
    std::cout << "Introduzca su contraseña: \033[8m";
    std::getline(std::cin, password);
    std::cout << "\033[28m";
    // 1. Preparar la sentencia:
    const char *sql = "SELECT ID, USERNAME, PASSWORD, ROLE FROM USER WHERE USERNAME = ? AND PASSWORD = ?;";
    sqlite3_stmt *stmt;
    if ((rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr)) != SQLITE_OK) {
        throw DatabaseError("Database error: No se ha podido preparar la consulta. " +
            std::string(sqlite3_errmsg(db)));
    }
    
    // 2. Enlazar los valores:
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    // 3. Ejecutar la sentencia:
    if ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Obtención de los valores de la tabla:
        int id = sqlite3_column_int(stmt, 0);
        std::string username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string password = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        // Mensaje de que todo está correcto
        std::cout << "\033[1;38;5;198m" << "Inicio de sesión exitoso. Bienvenido, " << username << "!\n" << "\033[0m";

        // Creación del objeto dependiendo del rol: user esta definido como atributo (std::shared_ptr<Users> user)
        user = UsersManager::makeUsers(role, id, password);
    }
    else { 
        sqlite3_finalize(stmt);
        throw InvalidCredentialsError(); // ya tiene un mensaje 
    }
    sqlite3_finalize(stmt);
    user->run();
}

void System::listUsers(){
    std::cout << "Listado de usuarios:\n";
    const char* sql = "SELECT ID, USERNAME, ROLE FROM USER;";
    sqlite3_stmt* stmt;
    
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        throw DatabaseError("Database error: No se ha podido preparar la consulta. " +
            std::string(sqlite3_errmsg(db)));
    }

    bool any = false;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        any = true;
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* username = sqlite3_column_text(stmt, 1);
        std::string role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        if (role == "doctor") {
            std::cout << "\033[1;38;5;33m";
        }
        else if (role == "patient") {
            std::cout << "\033[1;38;5;209m";
        }
        else if (role == "admin") {
            std::cout << "\033[1;38;5;11m";
        }
        std::cout << "[" << id << "] - Usuario: " << username  << "\033[0m \n";
    }
    if (!any) {
        std::cout << "No hay usuarios registrados.\n";
    }
    if (rc != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throw DatabaseError("Database error: Fallo en la lectura de usuarios. " +
            std::string(sqlite3_errmsg(db)));
    }
    sqlite3_finalize(stmt);
    std::cout << "\nEspere 2 segundos... \n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

void System::assignRobot() {
    bool found = false; // ¿hemos encontrado el robot más "antiguo"?
    AssistantRobot* robotWithMostTime = nullptr; // para que asigne al inicio el robotWithMostTime al primero de la cola
    size_t n = queueRobot.size(); // obtenemos los elementos de nuestra cola para recorrerlo, ya que no podemos usar un foreach porque la cola no implementa iteradores

    std::cout << "Espere mientras se le asigna un robot...\n"; // para hacerlo más "realista" y que no sea inmediato
    for (size_t i = 0; i < n; ++i) {
        AssistantRobot* robot = queueRobot.front(); // toma la referenceria del primero en una copia
        queueRobot.pop(); // lo elimina
        /*
        // hacemos un dos por uno: obtenemos el mejor robot e imprimimos la lista de los robots con su estado
        // sobrecarga del <<, imprimira lo siguiente:
        // std::cout << i + 1 << ") Nombre: " << robot->getName() << "\t - ID: " << robot->getId() << "\t - Estado: " << robot->getStatus() << "\n";
        */
        std::cout << i + 1 << ") " << *robot << "\n";
        if (robot->getStatus() == "available") { // si se encuentra libre
            if (robotWithMostTime == nullptr || *robot < *robotWithMostTime) { // sobrecargado, compara su activity para obtener el que más tiempo lleva libre
                // estamos implementando un set de manera manual, debido a que la cola no tiene iteradores
                robotWithMostTime = robot; // asignación del robot con más tiempo al "temporal"
            }
        }
        queueRobot.push(robot); // lo volvemos a introducir a la cola
    }
    std::this_thread::sleep_for(std::chrono::seconds(2)); // como he dicho, para hacerlo "realista"
    if (robotWithMostTime) { // si se ha encontrado un robot
        found = true; // lo hemos encontrado
        std::cout << "\nSe le ha asignado el robot identificado como " << robotWithMostTime->getName() << " con ID " << robotWithMostTime->getId() << "\n\n"
        << "Procesamiento de los datos del paciente... \n\n";
        // implementación a futuro...
        robotWithMostTime->getPatientId(); // identificación del paciente
        robotWithMostTime->getAppointmentId(); // identificación de la cita
        robotWithMostTime->printTicket(); // impresión del ticket
        robotWithMostTime->guidePatient(20); // 20 segundos de acompañamiento
        std::cout << "Espere 2 segundos para regresar al menú principal...\n"; // una pausa antes de mostrar de nuevo el menú
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    if (!found) { // caso en el que no hay robots disponibles
        std::cout << "No hay robots disponibles en este momento. Intentélo de nuevo más tarde.\n";
    }
}
