#include<stdio.h>
#include<string.h>
#include "common.h"

int patient_count = 0;
int doctor_count = 0;
int appointment_count = 0;

int main() {
    int choice;

    while(1) {
        printf("\n--- Clinic Scheduling System ---\n");
        printf("1. Patient Portal\n");
        printf("2. Doctor Portal\n");
        printf("3. Admin Portal\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                patient_access();
                break;
            case 2:
                doctor_access();
                break;
            case 3:
                admin_access();
                break;
            case 0:
                printf("Exiting system. Saving data...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}
