#include "System.h"
#include <iostream>
#include <thread>
#include <chrono>

// Constructor que inicializa los robots y la option a 0 para evitar errores
System::System() : neko(1, "Nekito", "available"), trueno(2, "Trueno", "available"), nevado(3, "Nevado", "available"), option(0) {
    std::cout << "Sistema hospitalario inicializado.\n";
    // Guardamos punteros a los robots en la cola
    queueRobot.push(&neko);
    queueRobot.push(&trueno);
    queueRobot.push(&nevado);
}

void System::run() {
    while (option != 2) { // protección de la entrada
        showMenu(); // cout del menú
        std::cin >> option; // lectura por terminal
        handleOption(option); // llamada a la función que deriva a un switch para cada caso
    }
}

void System::showMenu() {
    std::cout << "\n------------------------------------- \n\n"
    << "\033[1;32m" // color verde para diferenciar de los demás mensajes enviados por terminal!
    << "SISTEMA HOSPITALARIO\n"
    << "Seleccione una opción:\n"
    << "1. Acompañamiento del robot\n"
    << "2. Salir\n"
    << "\033[0m"
    << "\n------------------------------------- \n\n";
}

void System::handleOption(int option) {
    switch (option) {
        case 1:
            assignRobot(); // derivamos a la función que asigna un robot al paciente
            break;
        case 2:
            std::cout << "Saliendo del sistema hospitalario...\n"; // return 0;
            break;
        default:
            std::cout << "Opción no válida. Intente de nuevo.\n"; // vuelve a derivar al menú y luego al cin
            break;
    }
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
