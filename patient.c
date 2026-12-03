#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"
#include "health_tools.h"

static void search_doctor() {
    struct Doctor d[100];
    int count = load_doctors(d);
    int choice;
    int found = 0;
    char keyword[50];
    char lower_keyword[50];
    char lower_text[50];

    if (count == 0) {
        printf("No doctor data found!\n");
        return;
    }

    printf("\nSearch doctor by:\n");
    printf("1. Name\n");
    printf("2. Specialization\n");
    printf("Select an option: ");
    scanf("%d", &choice);
    getchar();
    if (choice != 1 && choice != 2) {
        printf("Invalid choice. Please try again.\n");
        return;
    }

    printf("Enter keyword: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    if (strlen(keyword) == 0) {
        printf("Keyword cannot be empty!\n");
        return;
    }
    to_lower_case(keyword, lower_keyword);

    for (int i = 0; i < count; i++) {
        if (choice == 1) {
            to_lower_case(d[i].name, lower_text);
        } else {
            to_lower_case(d[i].specialization, lower_text);
        }
        if (strstr(lower_text, lower_keyword) != NULL) {
            if (found == 0) {
                printf("\n%-5s %-25s %-20s %-15s %s\n", "ID", "Name", "Specialization", "Phone", "Consulting Hours");
            }
            printf("%-5d %-25s %-20s %-15s %s\n", d[i].id, d[i].name, d[i].specialization, d[i].phone, d[i].appointment_time);
            found = 1;
        }
    }

    if (found == 0) {
        printf("No doctor found!\n");
    }
}

static void view_doctor_details() {
    struct Doctor d[100];
    int count = load_doctors(d);
    int doctor_id;
    int found = 0;

    if (count == 0) {
        printf("No doctor data found!\n");
        return;
    }

    show_all_doctors();
    printf("Enter Doctor ID to view details: ");
    scanf("%d", &doctor_id);

    for (int i = 0; i < count; i++) {
        if (d[i].id == doctor_id) {
            printf("\n--- DOCTOR DETAILS ---\n");
            printf("Doctor ID: %d\n", d[i].id);
            printf("Name: %s\n", d[i].name);
            printf("Specialization: %s\n", d[i].specialization);
            printf("Phone: %s\n", d[i].phone);
            printf("Consulting Hours: %s\n", d[i].appointment_time);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Doctor not found!\n");
    }
}

void patient_portal(char email[50]) {
    int choice;
    do {
        printf("\n ............PATIENT PORTAL.............. \n");
        printf("1. Search Doctor\n");
        printf("2. View Doctor Details \n");
        printf("3. Book Appointment\n");
        printf("4. Cancel Appointment\n");
        printf("5. View Appointment History\n");
        printf("6. View Profile\n");
        printf("7. Create Profile\n");
        printf("8. Patient Health & Wellness Center\n");
        printf("0. Logout\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
             printf("Searching for doctors\n");
             search_doctor();
              break;
            case 2:
            printf("Showing doctor details\n");
            view_doctor_details();
             break;
            case 3:
             printf("Opening booking system\n");
             book_appointment(email);
              break;
            case 4:
             printf("Opening cancellation system\n");
             cancel_appointment(email);
              break;
            case 5:
            printf("Opening appointment history\n");
            view_appointment_history(email);
            break;
             case 6: view_patient_profile(email);
               break;
            case 7:
                create_patient_profile(email);
                break;
            case 8:
                health_center(email);
                break;
            case 0:
             printf("Logging out of Patient Portal\n");
             break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
