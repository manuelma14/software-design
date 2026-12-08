#ifndef USERSMANAGER_H
#define USERSMANAGER_H

#include <iostream>
#include <memory>
#include <map>
#include <sqlite3.h>
#include "Users.h"

class UsersManager{
    private:
        static std::map<std::string, std::shared_ptr<Users>> usersTypes;
    public:
        static void startPrototypes(sqlite3* db);
        static std::shared_ptr<Users> makeUsers(const std::string& role, int id, const std::string& password);
};

#endif