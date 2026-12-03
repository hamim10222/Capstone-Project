#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void show_all_doctors() {
    struct Doctor d[100];
    int count = load_doctors(d);

    if (count == 0) {
        printf("No doctors found!\n");
        return;
    }
    printf("\n%-5s %-25s %-20s %-15s %s\n", "ID", "Name", "Specialization", "Phone", "Consulting Hours");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-25s %-20s %-15s %s\n", d[i].id, d[i].name, d[i].specialization, d[i].phone, d[i].appointment_time);
    }
}

void add_new_doctor() {
    struct Doctor d;
    int max_id = 0;
    int total_doctors = 0;

    FILE *read_file = fopen("doctor_data.csv", "r");
    if (read_file != NULL) {
        struct Doctor temp;
        while (fscanf(read_file, "%d,%[^,],%[^,],%[^,],%[^,],%[^\n]\n", &temp.id, temp.email, temp.name, temp.specialization, temp.phone, temp.appointment_time) == 6) {
            if (temp.id > max_id) {
                max_id = temp.id;
            }
            total_doctors++;
        }
        fclose(read_file);
    }

    if (total_doctors >= 100) {
        printf("Doctor limit reached!\n");
        return;
    }

    d.id = max_id + 1;

    printf("\nEnter Doctor Email(@gmail.com): ");
    scanf("%49s", d.email);
    getchar();
    if (!valid_email(d.email)) {
        printf("Invalid email format. Please use a valid Gmail address.\n");
        return;
    }
    if (get_doctor_id(d.email) != 0) {
        printf("A doctor with this email already exists!\n");
        return;
    }

    printf("Enter Doctor Name: ");
    fgets(d.name, sizeof(d.name), stdin);
    d.name[strcspn(d.name, "\n")] = '\0';

    printf("Enter Specialization: ");
    fgets(d.specialization, sizeof(d.specialization), stdin);
    d.specialization[strcspn(d.specialization, "\n")] = '\0';

    printf("Enter Phone: ");
    scanf("%19s", d.phone);
    getchar();

    printf("Enter Appointment Time (e.g. 9AM-5PM): ");
    fgets(d.appointment_time, sizeof(d.appointment_time), stdin);
    d.appointment_time[strcspn(d.appointment_time, "\n")] = '\0';

    if (strlen(d.name) == 0 || strlen(d.specialization) == 0 || strlen(d.appointment_time) == 0) {
        printf("All fields are required!\n");
        return;
    }
    if (!valid_phone(d.phone)) {
        printf("Invalid phone number! Use digits only (10-15 digits).\n");
        return;
    }

    FILE *file = fopen("doctor_data.csv", "a");
    if (file == NULL) {
        printf("Error! Couldn't open file.\n");
        return;
    }

    fprintf(file, "%d,%s,%s,%s,%s,%s\n", d.id, d.email, d.name, d.specialization, d.phone, d.appointment_time);
    fclose(file);

    doctor_count++;
    log_activity("Admin added a new doctor");
    printf("Doctor added successfully! Doctor ID: %d\n", d.id);
}

static void update_doctor() {
    struct Doctor d[100];
    int count = load_doctors(d);
    int doctor_id;
    int index = -1;
    struct Doctor new_d;

    if (count == 0) {
        printf("No doctors found!\n");
        return;
    }

    show_all_doctors();
    printf("Enter Doctor ID to update: ");
    scanf("%d", &doctor_id);
    getchar();

    for (int i = 0; i < count; i++) {
        if (d[i].id == doctor_id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Doctor not found!\n");
        return;
    }

    printf("Enter new Name: ");
    fgets(new_d.name, sizeof(new_d.name), stdin);
    new_d.name[strcspn(new_d.name, "\n")] = '\0';

    printf("Enter new Specialization: ");
    fgets(new_d.specialization, sizeof(new_d.specialization), stdin);
    new_d.specialization[strcspn(new_d.specialization, "\n")] = '\0';

    printf("Enter new Phone: ");
    scanf("%19s", new_d.phone);
    getchar();

    printf("Enter new Appointment Time (e.g. 9AM-5PM): ");
    fgets(new_d.appointment_time, sizeof(new_d.appointment_time), stdin);
    new_d.appointment_time[strcspn(new_d.appointment_time, "\n")] = '\0';

    if (strlen(new_d.name) == 0 || strlen(new_d.specialization) == 0 || strlen(new_d.appointment_time) == 0) {
        printf("All fields are required!\n");
        return;
    }
    if (!valid_phone(new_d.phone)) {
        printf("Invalid phone number! Use digits only (10-15 digits).\n");
        return;
    }

    strcpy(d[index].name, new_d.name);
    strcpy(d[index].specialization, new_d.specialization);
    strcpy(d[index].phone, new_d.phone);
    strcpy(d[index].appointment_time, new_d.appointment_time);
    save_doctors(d, count);

    log_activity("Admin updated doctor details");
    printf("Doctor details updated successfully!\n");
}

static void remove_doctor() {
    struct Doctor d[100];
    struct appointment a[1000];
    struct Slot s[1000];
    int count = load_doctors(d);
    int appointment_total = load_appointments(a);
    int slot_count = load_slots(s);
    int doctor_id;
    int index = -1;
    int new_count = 0;
    int today = get_today_number();
    char confirm;

    if (count == 0) {
        printf("No doctors found!\n");
        return;
    }

    show_all_doctors();
    printf("Enter Doctor ID to remove: ");
    scanf("%d", &doctor_id);

    for (int i = 0; i < count; i++) {
        if (d[i].id == doctor_id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Doctor not found!\n");
        return;
    }

    for (int i = 0; i < appointment_total; i++) {
        if (a[i].doctor_id == doctor_id && date_to_number(a[i].date) >= today) {
            printf("Cannot remove! This doctor has upcoming appointments. Cancel them first.\n");
            return;
        }
    }

    printf("Confirm removal of Dr. %s? (y/n): ", d[index].name);
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Doctor record kept.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        d[i] = d[i + 1];
    }
    save_doctors(d, count - 1);

    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id != doctor_id) {
            s[new_count] = s[i];
            new_count++;
        }
    }
    save_slots(s, new_count);

    doctor_count--;
    log_activity("Admin removed a doctor");
    printf("Doctor removed successfully!\n");
}

void manage_doctor_records() {
    int choice;
    do {
        printf("\n--- MANAGE DOCTOR RECORDS ---\n");
        printf("1. View All Doctors\n");
        printf("2. Update Doctor Details\n");
        printf("3. Remove Doctor\n");
        printf("0. Back\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: show_all_doctors(); break;
            case 2: update_doctor(); break;
            case 3: remove_doctor(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
