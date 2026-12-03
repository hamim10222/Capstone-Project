#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

int get_next_id(char filename[]) {
    int id;
    int max_id = 0;
    char rest[300];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 1;
    }
    while (fscanf(file, "%d,%[^\n]\n", &id, rest) == 2) {
        if (id > max_id) {
            max_id = id;
        }
    }
    fclose(file);
    return max_id + 1;
}

int load_patients(struct Patient p[]) {
    int count = 0;
    FILE *file = fopen("patient_data.csv", "r");
    if (file == NULL) {
        return 0;
    }
    while (count < 1000 && fscanf(file, "%d,%[^,],%[^,],%d,%[^\n]\n", &p[count].id, p[count].email, p[count].name, &p[count].age, p[count].phone) == 5) {
        count++;
    }
    fclose(file);
    return count;
}

void save_patients(struct Patient p[], int count) {
    FILE *file = fopen("patient_data.csv", "w");
    if (file == NULL) {
        printf("File opening failed!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%d,%s\n", p[i].id, p[i].email, p[i].name, p[i].age, p[i].phone);
    }
    fclose(file);
}

int load_doctors(struct Doctor d[]) {
    int count = 0;
    FILE *file = fopen("doctor_data.csv", "r");
    if (file == NULL) {
        return 0;
    }
    while (count < 100 && fscanf(file, "%d,%[^,],%[^,],%[^,],%[^,],%[^\n]\n", &d[count].id, d[count].email, d[count].name, d[count].specialization, d[count].phone, d[count].appointment_time) == 6) {
        count++;
    }
    fclose(file);
    return count;
}

void save_doctors(struct Doctor d[], int count) {
    FILE *file = fopen("doctor_data.csv", "w");
    if (file == NULL) {
        printf("File opening failed!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%s,%s,%s\n", d[i].id, d[i].email, d[i].name, d[i].specialization, d[i].phone, d[i].appointment_time);
    }
    fclose(file);
}

int load_slots(struct Slot s[]) {
    int count = 0;
    FILE *file = fopen("slots.csv", "r");
    if (file == NULL) {
        return 0;
    }
    while (count < 1000 && fscanf(file, "%d,%[^,],%[^,],%d\n", &s[count].doctor_id, s[count].date, s[count].time, &s[count].booked) == 4) {
        count++;
    }
    fclose(file);
    return count;
}

int save_slots(struct Slot s[], int count) {
    FILE *file = fopen("slots.csv", "w");
    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%d\n", s[i].doctor_id, s[i].date, s[i].time, s[i].booked);
    }
    fclose(file);
    return 1;
}

int load_appointments(struct appointment a[]) {
    int count = 0;
    FILE *file = fopen("appointments.csv", "r");
    if (file == NULL) {
        return 0;
    }
    while (count < 1000 && fscanf(file, "%d,%d,%d,%[^,],%[^\n]\n", &a[count].id, &a[count].patient_id, &a[count].doctor_id, a[count].date, a[count].time) == 5) {
        count++;
    }
    fclose(file);
    return count;
}

int save_appointments(struct appointment a[], int count) {
    FILE *file = fopen("appointments.csv", "w");
    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%d,%d,%s,%s\n", a[i].id, a[i].patient_id, a[i].doctor_id, a[i].date, a[i].time);
    }
    fclose(file);
    return 1;
}

int get_patient_id(char email[50]) {
    struct Patient p[1000];
    int count = load_patients(p);
    for (int i = 0; i < count; i++) {
        if (strcmp(email, p[i].email) == 0) {
            return p[i].id;
        }
    }
    return 0;
}

int get_doctor_id(char email[50]) {
    struct Doctor d[100];
    int count = load_doctors(d);
    for (int i = 0; i < count; i++) {
        if (strcmp(email, d[i].email) == 0) {
            return d[i].id;
        }
    }
    return 0;
}

void get_patient_name(int id, char name[50]) {
    struct Patient p[1000];
    int count = load_patients(p);
    strcpy(name, "Unknown");
    for (int i = 0; i < count; i++) {
        if (p[i].id == id) {
            strcpy(name, p[i].name);
            break;
        }
    }
}

void get_doctor_name(int id, char name[50]) {
    struct Doctor d[100];
    int count = load_doctors(d);
    strcpy(name, "Unknown");
    for (int i = 0; i < count; i++) {
        if (d[i].id == id) {
            strcpy(name, d[i].name);
            break;
        }
    }
}
