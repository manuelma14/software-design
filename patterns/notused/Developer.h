#ifndef DEVELOPER_H
#define DEVELOPER_H

#include <iostream>
#include <memory>
#include "Admin.h"

class Developer {
private:
    std::string developerId;
    std::string data;
    std::string password;
    std::unique_ptr<Admin[]> admins; // relación 1-N
public:
    // constructor
    Developer(std::string id, std::string data, std::string password);    
    // dar de alta a un nuevo administrador
    void addAdmin();
    // registro del developer
    void registerUser();
};

#endif