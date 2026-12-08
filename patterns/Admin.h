#ifndef ADMIN_H
#define ADMIN_H


#include <iostream>
#include <memory>
#include <sqlite3.h>
#include <map>
#include "Users.h"
#include "Doctor.h"
#include "Command.h"


class Admin : public Users {
   private:
      int id;
      ContactData data;
      std::string password;
      sqlite3* db;
      int rc;
      char *errMsg = 0;
      int option; // será nuestro std::cin para seleccionar en el menú
      std::map<int, std::shared_ptr<Command>> commands;
      void setupCommands();
   public:
      // constructor
      Admin(int id, const std::string& password, sqlite3* db);
      void run() override;
      void showMenu() override;
      void handleOption(int option);
      std::string getRole() const override;
      // método para añadir un doctor al sistema
      void addDoctor();
      // gestión de la agenda hospitalaria
      void hospitalSchedule();
      void showDoctors();
      void showAppointments();
      // patrón prototype ---
      std::shared_ptr<Users> clone(int id, const std::string& password) const;
      void initializeCommands();
};

#endif