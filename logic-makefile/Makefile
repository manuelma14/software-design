.SILENT:

# Compilador y flags
CC = g++
CFLAGS = -Wall -g

# Archivos fuente
SOURCES = main.cpp \
          SpeakerActuator.cpp \
          ScreenActuator.cpp \
          Admin.cpp \
          Schedule.cpp \
          Appointment.cpp \
          Developer.cpp \
          Doctor.cpp \
          Patient.cpp \
          AssistantRobot.cpp \
          LIDARSensor.cpp \
          LineSensor.cpp \
          UltrasonicSensor.cpp \
          NotificationSystem.cpp \
          System.cpp

# Archivos objeto generados
OBJECTS = $(SOURCES:.cpp=.o)

# Archivos de cabecera (para dependencias)
HEADERS = SpeakerActuator.h \
          ScreenActuator.h \
          Admin.h \
          Schedule.h \
          Appointment.h \
          Developer.h \
          Doctor.h \
          Patient.h \
          AssistantRobot.h \
          LIDARSensor.h \
          LineSensor.h \
          UltrasonicSensor.h \
          NotificationSystem.h \
          System.h \
          ContactData.h

# Regla principal
main: $(OBJECTS)
	$(CC) $(CFLAGS) -o main $(OBJECTS)
	echo "Para ejecutar use ./main"

# Regla genérica para compilar cada .cpp en .o
%.o: %.cpp $(HEADERS)
	$(CC) $(CFLAGS) -c $<

# Limpieza de archivos temporales
clean:
	rm -f *.o main
