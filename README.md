# Diseño del Software (C++ & SQLite)

Este repositorio reúne las prácticas de la asignatura **Diseño del Software**, centradas en el desarrollo progresivo de un proyecto de gran escala en **C++** orientado a objetos: un sistema de gestión hospitalaria y atención mediante robots asistentes. A lo largo de las distintas entregas se aborda la arquitectura modular en múltiples ficheros (`.h` y `.cpp`), el manejo de memoria dinámica, la automatización de compilación, la persistencia de datos y la documentación técnica.


## Prácticas del Proyecto (C++)

1. **Práctica 1 – Arquitectura Orientada a Objetos y Diseño Modular:** Diseño e implementación de la jerarquía de clases del sistema hospitalario (`System`, `Admin`, `Doctor`, `Patient`, `Developer`, `Appointment`, `Schedule`, `NotificationSystem`) junto con el robot asistente y sus periféricos (`AssistantRobot`, `LIDARSensor`, `LineSensor`, `UltrasonicSensor`, `ScreenActuator`, `SpeakerActuator`).
2. **Práctica 2 – Gestión de Memoria Dinámica y Estructuras:** Implementación de una clase contenedora propia (`Coleccion`) con gestión manual de memoria dinámica, punteros, constructores de copia y liberación segura de recursos.
3. **Práctica 3 – Automatización con Makefiles y Lógica del Robot:** Integración de compilación modular mediante `Makefile` y desarrollo de la lógica operativa del `AssistantRobot` y su interacción con el sistema central (`System`).
4. **Práctica 4 – Persistencia de Datos en el Sistema:** Conexión del proyecto en C++ con una base de datos relacional (`appointment_system.db`), implementando la gestión persistente de usuarios (`Users`), roles administrativos y citas médicas.
5. **Práctica 5 – Manejo de Excepciones y Documentación con Doxygen:** Incorporación de control de errores robusto mediante excepciones personalizadas (`Errors.h`, como `DatabaseError` o `InvalidCredentialsError`) y generación de documentación técnica navegable en HTML a partir del código fuente usando **Doxygen**.
5. **Práctica 6 – Patrones de Diseño:** Refactorización y ampliación de la arquitectura aplicando patrones de diseño clásicos (como *Singleton*, *Factory*, *Observer* o *Strategy*) para desacoplar componentes, flexibilizar la creación de objetos y mejorar la escalabilidad y mantenibilidad del sistema.

---

## Módulo de Bases de Datos y SQL (`base-de-datos`)

De forma complementaria al proyecto principal, el repositorio incluye una carpeta de ejercicios prácticos sobre **bases de datos relacionales con SQLite en C++**. En este bloque se trabaja la conexión desde código nativo y la ejecución de sentencias SQL fundamentales:
* **Definición de esquemas (`sql_create`):** Creación de tablas relacionales y definición de claves.
* **Operaciones CRUD (`sql_insert_*`, `sql_list_orders`, `sql_update_order`, `sql_delete_person`):** Inserción de registros (personas, direcciones, pedidos), consultas filtradas (`SELECT ... WHERE`), actualización de datos y borrado seguro.
* **Consultas de agregación (`sql_report_stats`):** Generación de informes y estadísticas directamente desde la base de datos.