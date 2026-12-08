#ifndef SHOWDOCTORSCOMMAND_H
#define SHOWDOCTORSCOMMAND_H

#include "Command.h"
#include "System.h"
#include "Admin.h"

class ShowDoctorsCommand : public Command{
    public:
        ShowDoctorsCommand(Admin* adm) : Command (adm){}
        void execute() override{
            admin->showDoctors();
        }
};

#endif