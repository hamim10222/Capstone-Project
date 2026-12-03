#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

static void show_all_patients() {
    struct Patient p[1000];
    int count = load_patients(p);

    if (count == 0) {
        printf("No patients found!\n");
        return;
    }
    printf("\n%-5s %-30s %-22s %-5s %s\n", "ID", "Email", "Name", "Age", "Phone");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-30s %-22s %-5d %s\n", p[i].id, p[i].email, p[i].name, p[i].age, p[i].phone);
    }
}

static void update_patient() {
    struct Patient p[1000];
    int count = load_patients(p);
    int patient_id;
    int index = -1;
    struct Patient new_p;

    if (count == 0) {
        printf("No patients found!\n");
        return;
    }

    show_all_patients();
    printf("Enter Patient ID to update: ");
    scanf("%d", &patient_id);
    getchar();

    for (int i = 0; i < count; i++) {
        if (p[i].id == patient_id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Patient not found!\n");
        return;
    }

    printf("Enter new Name: ");
    fgets(new_p.name, sizeof(new_p.name), stdin);
    new_p.name[strcspn(new_p.name, "\n")] = '\0';
    if (strlen(new_p.name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter new Age: ");
    scanf("%d", &new_p.age);
    if (new_p.age < 1 || new_p.age > 120) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter new Phone: ");
    scanf("%19s", new_p.phone);
    if (!valid_phone(new_p.phone)) {
        printf("Invalid phone number! Use digits only (10-15 digits).\n");
        return;
    }

    strcpy(p[index].name, new_p.name);
    p[index].age = new_p.age;
    strcpy(p[index].phone, new_p.phone);
    save_patients(p, count);

    log_activity("Admin updated a patient record");
    printf("Patient record updated successfully!\n");
}

static void delete_patient() {
    struct Patient p[1000];
    struct appointment a[1000];
    int count = load_patients(p);
    int appointment_total = load_appointments(a);
    int patient_id;
    int index = -1;
    int today = get_today_number();
    char confirm;

    if (count == 0) {
        printf("No patients found!\n");
        return;
    }

    show_all_patients();
    printf("Enter Patient ID to delete: ");
    scanf("%d", &patient_id);

    for (int i = 0; i < count; i++) {
        if (p[i].id == patient_id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Patient not found!\n");
        return;
    }

    for (int i = 0; i < appointment_total; i++) {
        if (a[i].patient_id == patient_id && date_to_number(a[i].date) >= today) {
            printf("Cannot delete! This patient has upcoming appointments. Cancel them first.\n");
            return;
        }
    }

    printf("Confirm deletion of patient %s? (y/n): ", p[index].name);
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Patient record kept.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        p[i] = p[i + 1];
    }
    save_patients(p, count - 1);

    patient_count--;
    log_activity("Admin deleted a patient record");
    printf("Patient record deleted successfully!\n");
}

void manage_patient_records() {
    int choice;
    do {
        printf("\n--- MANAGE PATIENT RECORDS ---\n");
        printf("1. View All Patients\n");
        printf("2. Update Patient Details\n");
        printf("3. Delete Patient Record\n");
        printf("0. Back\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: show_all_patients(); break;
            case 2: update_patient(); break;
            case 3: delete_patient(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
