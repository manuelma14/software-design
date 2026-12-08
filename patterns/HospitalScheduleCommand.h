#ifndef HOSPITALSCHEDULECOMMAND_H
#define HOSPITALSCHEDULECOMMAND_H

#include "Command.h"
#include "System.h"
#include "Admin.h"

class HospitalScheduleCommand : public Command{
    public:
        HospitalScheduleCommand(Admin* adm) : Command (adm){}
        void execute() override{
            admin->hospitalSchedule();
        }
};

#endif