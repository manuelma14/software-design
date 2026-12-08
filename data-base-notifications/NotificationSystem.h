#ifndef NOTIFICATIONSYSTEM_H
#define NOTIFICATIONSYSTEM_H

#include <iostream>

// todo en un mismo lugar
struct NotificationInfo {
    std::string place;
    std::string date;
    std::string time;
};

// enumerador para evitar arrays
enum NotificationType {
    confirmation,
    reminder,
    change,
    cancellation
};

class NotificationSystem {
private:
    std::string notificationId;
    NotificationInfo info;
    NotificationType type;
    std::string message;
public:
    // constructor
    NotificationSystem(std::string id, NotificationInfo info, NotificationType type, std::string message);
    NotificationInfo getInfo();
    // deberá identificar el remitente y enviar la notificación correspondiente
    void sendNotification();
};

#endif
