#ifndef ERRORS_H
#define ERRORS_H

#include <stdexcept>
#include <string>

class DatabaseError : public std::runtime_error {
public:
    explicit DatabaseError(const std::string &msg) : std::runtime_error(msg) {}
};

class InvalidCredentialsError : public std::runtime_error {
public:
    explicit InvalidCredentialsError(
        const std::string& msg = "Usuario o contraseña incorrectos.")
        : std::runtime_error(msg) {}
};

#endif
