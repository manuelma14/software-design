#include "Users.h"
#include <iostream>

Users::Users(int id, const std::string& password) : id(id), password(password) {
}
Users::~Users() = default;

int Users::getId() { 
    return id; 
}