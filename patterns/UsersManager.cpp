#include "UsersManager.h"
#include "Doctor.h"
#include "Patient.h"
#include "Admin.h"

// Inicializar el mapa estático
std::map<std::string, std::shared_ptr<Users>> UsersManager::usersTypes;

// Inicializar prototipos
void UsersManager::startPrototypes(sqlite3* db) {
    // IMPORTANTE: Guardamos la conexión a BD en los prototipos
    usersTypes["doctor"] = std::make_shared<Doctor>(0, "", db); // prototipos vacíos
    usersTypes["patient"] = std::make_shared<Patient>(0, "", db);
    usersTypes["admin"] = std::make_shared<Admin>(0, "", db);
}

std::shared_ptr<Users> UsersManager::makeUsers(const std::string& role, int id, const std::string& password){
    return usersTypes.at(role)->clone(id, password);
}