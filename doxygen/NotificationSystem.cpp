#include "NotificationSystem.h"
#include <iostream>

// constructor
NotificationSystem::NotificationSystem(std::string id, NotificationInfo info, NotificationType type, std::string message)
    : notificationId(id), info(info), type(type), message(message) {
    std::cout << "Sistema de notificación creado con ID: " << id << "\n";
}

NotificationInfo NotificationSystem::getInfo() {
    return info;
}

void NotificationSystem::sendNotification() {
    std::cout << "Enviando notificación...\n";
}

