.SILENT:

# Compilador y flags
CC = g++
CFLAGS = -Wall -g
LDFLAGS = -lsqlite3

# Archivos fuente principales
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
          System.cpp \
          Users.cpp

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
          ContactData.h \
          Users.h \
          Errors.h

# Regla principal: compila todo y crea la base de datos
all: main create_db
	@echo "Creando base de datos..."
	@./create_db
	@echo "Compilación completada y base de datos lista."
	@echo "Ejecuta con: ./main"

# Compilar el programa principal
main: $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o main

# Compilar el script de creación de tabla
create_db: createTableUsers.cpp
	$(CC) createTableUsers.cpp $(LDFLAGS) -o create_db

# Regla genérica para compilar cada .cpp en .o
%.o: %.cpp $(HEADERS)
	$(CC) $(CFLAGS) -c $<

# Limpieza de archivos temporales
clean:
	rm -f *.o main create_db

# Limpieza total (incluye la base de datos)
clean-all:
	rm -f *.o main create_db appointment_system.db
	@echo "Limpieza completada."
	@echo "Todo eliminado, incluyendo la base de datos."
