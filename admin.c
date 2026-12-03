#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void admin_portal() {
    int choice;
    do {
        printf("\n..............ADMIN PORTAL ..............\n");
        printf("1. Add New Doctor\n");
        printf("2. Manage Doctor Records \n");
        printf("3. Manage Doctor Schedule \n");
        printf("4. Manage Patient Records\n");
        printf("5. Cancel an Appointment \n");
        printf("6. Generate Daily Report\n");
        printf("7. Backup Data Files\n");
        printf("8. Review Activity Logs\n");
        printf("0. Logout\n");

        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: printf("Opening doctor registration\n");
            add_new_doctor();
             break;
            case 2: printf("Opening doctor records management\n");
            manage_doctor_records();
             break;
            case 3: printf("Opening schedule management\n");
            manage_doctor_schedule();
             break;
            case 4: printf("Managing patient records\n");
            manage_patient_records();
             break;
            case 5: printf("Opening administrative cancellation system\n");
            admin_cancel_appointment();
             break;
            case 6: printf("Generating daily appointment report\n");
            generate_daily_report();
             break;
            case 7: printf("Backing up .csv data files\n");
            backup_data_files();
             break;
            case 8: printf("Opening activity_log.csv\n");
            review_activity_logs();
             break;
            case 0: printf("Logging out of Admin Portal\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
