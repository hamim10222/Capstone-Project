CC = gcc
CFLAGS = -Wall
TARGET = app.exe
SRC = admin.c appointment.c auth.c common.c doctor.c doctor_management.c doctor_schedule.c health_tools.c main.c patient.c patient_management.c patient_profile.c report_management.c schedule_management.c storage.c

all: $(TARGET)

$(TARGET): $(SRC) common.h health_tools.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
