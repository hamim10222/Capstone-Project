#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void doctor_portal(char email[50]) {
    int choice;
    int doctor_id = get_doctor_id(email);

    if (doctor_id == 0) {
        printf("No doctor record found for this account. Please contact the admin.\n");
        return;
    }

    do {
        printf("\n ..........DOCTOR PORTAL......... \n");
        printf("1. View Daily Schedule\n");
        printf("2. View Patient Details\n");
        printf("0. Logout\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
             printf("Showing daily schedule...\n");
             view_doctor_schedule(doctor_id);
              break;
            case 2:
            printf("Showing patient details...\n");
            view_patient_details_for_doctor(doctor_id);
             break;
            case 0:
             printf("Logging out of Doctor Portal...\n");
              break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
