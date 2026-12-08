#ifndef CONTACTDATA_H
#define CONTACTDATA_H

#include <iostream>

// unificación en un solo archivo ya que comparten: admin, medico y paciente

struct ContactData {
    std::string name;
    std::string email;
    std::string birthDate;
};

#endif