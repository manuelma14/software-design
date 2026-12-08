#ifndef ADDDOCTORCOMMAND_H
#define ADDDOCTORCOMMAND_H

#include "Command.h"
#include "System.h"
#include "Admin.h"

class AddDoctorCommand : public Command{
    public:
        AddDoctorCommand(Admin* adm) : Command (adm){}
        void execute() override{
            admin->addDoctor();
        }
};

#endif