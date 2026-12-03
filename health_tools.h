#ifndef HEALTH_TOOLS_H
#define HEALTH_TOOLS_H

struct HealthRecord {
    int id;
    int patient_id;
    char type[10];
    char value1[20];
    char value2[20];
    char unit[10];
    char date[20];
    char time[20];
};

void health_center(char email[50]);

#endif
