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
    protected:
        int id;
        std::string password;
    private:
        ContactData data;
    public:
        Users(int id, const std::string& password);
        virtual ~Users();
        int getId();
        // Polimorfismo
        virtual void run() = 0;
        virtual void showMenu() = 0;
        virtual std::string getRole() const = 0;
        // PATRÓN PROTOTYPE ----
        virtual std::shared_ptr<Users> clone(int id, const std::string& password) const = 0;

        // setters:
        void setId(int newId){ id = newId; }
        void setPassword(const std::string& newPassword){ password = newPassword; }

};

#endif