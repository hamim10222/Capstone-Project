#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void view_doctor_schedule(int doctor_id) {
    struct appointment a[1000];
    int count = load_appointments(a);
    int found = 0;
    char date[20];
    char patient_name[50];

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%19s", date);
    if (!valid_date(date)) {
        printf("Invalid date! Please use DD-MM-YYYY.\n");
        return;
    }

    printf("\n--- SCHEDULE FOR %s ---\n", date);
    for (int i = 0; i < count; i++) {
        if (a[i].doctor_id == doctor_id && strcmp(a[i].date, date) == 0) {
            get_patient_name(a[i].patient_id, patient_name);
            printf("Appointment ID: %d | Time: %s | Patient: %s\n", a[i].id, a[i].time, patient_name);
            found = 1;
        }
    }

    if (found == 0) {
        printf("No appointments on this date.\n");
    }
}

void view_patient_details_for_doctor(int doctor_id) {
    struct appointment a[1000];
    struct Patient p[1000];
    int count = load_appointments(a);
    int total_patients = load_patients(p);
    int today = get_today_number();
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (a[i].doctor_id == doctor_id && date_to_number(a[i].date) >= today) {
            for (int j = 0; j < total_patients; j++) {
                if (p[j].id == a[i].patient_id) {
                    printf("\n--- APPOINTMENT %d (%s at %s) ---\n", a[i].id, a[i].date, a[i].time);
                    printf("Patient ID: %d\n", p[j].id);
                    printf("Name: %s\n", p[j].name);
                    printf("Age: %d\n", p[j].age);
                    printf("Phone: %s\n", p[j].phone);
                    found = 1;
                }
            }
        }
    }

    if (found == 0) {
        printf("No upcoming patients found!\n");
    }
}
