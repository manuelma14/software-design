#ifndef COMMAND_H
#define COMMAND_H

class System;
class Admin;

class Command{
    protected:
        Admin* admin;
    public:
        Command(Admin* adm) : admin(adm){}
        virtual void execute() = 0;
        virtual ~Command() = default;
};

#endif