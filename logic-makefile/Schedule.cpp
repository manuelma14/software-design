#include "Schedule.h"
#include <iostream>

// constructor
Schedule::Schedule(TimeData time, std::string structure)
    : time(time), structure(structure) {
    std::cout << "Agenda creada correctamente. \n";
}

void Schedule::viewSchedule() {
    std::cout << "Mostrando la agenda...\n";
}
