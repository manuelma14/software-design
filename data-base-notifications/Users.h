#ifndef USERS_H
#define USERS_H

#include <iostream>
#include <memory>

struct ContactData {
    std::string name;
    std::string email;
    std::string birthDate;
};

class Users {
    private:
        int id;
        std::string password;
        ContactData data;
    public:
        Users(int id, const std::string& password);
        virtual ~Users();
        int getId();
        // Polimorfismo
        virtual void run() = 0;
        virtual void showMenu() = 0;
        virtual std::string getRole() const = 0;

};

#endif