#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

static int show_doctor_slots(int doctor_id) {
    struct Slot s[1000];
    int slot_count = load_slots(s);
    int found = 0;

    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id == doctor_id) {
            if (found == 0) {
                printf("\n%-8s %-12s %-8s %s\n", "Slot No", "Date", "Time", "Status");
            }
            printf("%-8d %-12s %-8s %s\n", i + 1, s[i].date, s[i].time, s[i].booked == 1 ? "Booked" : "Available");
            found++;
        }
    }
    return found;
}

static void add_slot() {
    struct Doctor d[100];
    struct Slot s[1000];
    struct Slot new_slot;
    int total_doctors = load_doctors(d);
    int slot_count = load_slots(s);
    int found = 0;
    char action[200];

    if (total_doctors == 0) {
        printf("No doctors found! Add a doctor first.\n");
        return;
    }

    show_all_doctors();
    printf("Enter Doctor ID: ");
    scanf("%d", &new_slot.doctor_id);
    for (int i = 0; i < total_doctors; i++) {
        if (d[i].id == new_slot.doctor_id) {
            found = 1;
        }
    }
    if (found == 0) {
        printf("Doctor not found!\n");
        return;
    }

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%19s", new_slot.date);
    if (!valid_date(new_slot.date)) {
        printf("Invalid date! Please use DD-MM-YYYY.\n");
        return;
    }
    if (date_to_number(new_slot.date) < get_today_number()) {
        printf("Date cannot be in the past!\n");
        return;
    }

    printf("Enter Time (HH:MM, 24-hour): ");
    scanf("%19s", new_slot.time);
    if (!valid_time(new_slot.time)) {
        printf("Invalid time! Please use HH:MM (24-hour).\n");
        return;
    }

    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id == new_slot.doctor_id && strcmp(s[i].date, new_slot.date) == 0 && strcmp(s[i].time, new_slot.time) == 0) {
            printf("This slot already exists!\n");
            return;
        }
    }
    if (slot_count >= 1000) {
        printf("Slot limit reached!\n");
        return;
    }

    new_slot.booked = 0;
    FILE *file = fopen("slots.csv", "a");
    if (file == NULL) {
        printf("Error! Couldn't open file.\n");
        return;
    }
    fprintf(file, "%d,%s,%s,%d\n", new_slot.doctor_id, new_slot.date, new_slot.time, new_slot.booked);
    fclose(file);

    sprintf(action, "Admin added slot for Doctor ID %d on %s at %s", new_slot.doctor_id, new_slot.date, new_slot.time);
    log_activity(action);
    printf("Slot added successfully!\n");
}

static void view_doctor_slots() {
    int doctor_id;

    show_all_doctors();
    printf("Enter Doctor ID: ");
    scanf("%d", &doctor_id);

    if (show_doctor_slots(doctor_id) == 0) {
        printf("No slots found for this doctor.\n");
    }
}

static void update_slot() {
    struct Slot s[1000];
    int slot_count;
    int doctor_id;
    int slot_choice;
    char new_date[20];
    char new_time[20];
    char action[200];

    show_all_doctors();
    printf("Enter Doctor ID: ");
    scanf("%d", &doctor_id);

    if (show_doctor_slots(doctor_id) == 0) {
        printf("No slots found for this doctor.\n");
        return;
    }

    slot_count = load_slots(s);
    printf("Enter Slot No to update: ");
    scanf("%d", &slot_choice);
    if (slot_choice < 1 || slot_choice > slot_count || s[slot_choice - 1].doctor_id != doctor_id) {
        printf("Invalid slot number!\n");
        return;
    }
    if (s[slot_choice - 1].booked == 1) {
        printf("Booked slot cannot be updated. Cancel the appointment first.\n");
        return;
    }

    printf("Enter New Date (DD-MM-YYYY): ");
    scanf("%19s", new_date);
    if (!valid_date(new_date)) {
        printf("Invalid date! Please use DD-MM-YYYY.\n");
        return;
    }
    if (date_to_number(new_date) < get_today_number()) {
        printf("Date cannot be in the past!\n");
        return;
    }

    printf("Enter New Time (HH:MM, 24-hour): ");
    scanf("%19s", new_time);
    if (!valid_time(new_time)) {
        printf("Invalid time! Please use HH:MM (24-hour).\n");
        return;
    }

    for (int i = 0; i < slot_count; i++) {
        if (i != slot_choice - 1 && s[i].doctor_id == doctor_id && strcmp(s[i].date, new_date) == 0 && strcmp(s[i].time, new_time) == 0) {
            printf("This slot already exists!\n");
            return;
        }
    }

    strcpy(s[slot_choice - 1].date, new_date);
    strcpy(s[slot_choice - 1].time, new_time);
    save_slots(s, slot_count);

    sprintf(action, "Admin updated slot for Doctor ID %d to %s at %s", doctor_id, new_date, new_time);
    log_activity(action);
    printf("Slot updated successfully!\n");
}

static void remove_slot() {
    struct Slot s[1000];
    int slot_count;
    int doctor_id;
    int slot_choice;
    char action[200];

    show_all_doctors();
    printf("Enter Doctor ID: ");
    scanf("%d", &doctor_id);

    if (show_doctor_slots(doctor_id) == 0) {
        printf("No slots found for this doctor.\n");
        return;
    }

    slot_count = load_slots(s);
    printf("Enter Slot No to remove: ");
    scanf("%d", &slot_choice);
    if (slot_choice < 1 || slot_choice > slot_count || s[slot_choice - 1].doctor_id != doctor_id) {
        printf("Invalid slot number!\n");
        return;
    }
    if (s[slot_choice - 1].booked == 1) {
        printf("Booked slot cannot be removed. Cancel the appointment first.\n");
        return;
    }

    sprintf(action, "Admin removed slot for Doctor ID %d on %s at %s", doctor_id, s[slot_choice - 1].date, s[slot_choice - 1].time);
    for (int i = slot_choice - 1; i < slot_count - 1; i++) {
        s[i] = s[i + 1];
    }
    save_slots(s, slot_count - 1);

    log_activity(action);
    printf("Slot removed successfully!\n");
}

void manage_doctor_schedule() {
    int choice;
    do {
        printf("\n--- MANAGE DOCTOR SCHEDULE ---\n");
        printf("1. Add Appointment Slot\n");
        printf("2. View Doctor Slots\n");
        printf("3. Update Appointment Slot\n");
        printf("4. Remove Appointment Slot\n");
        printf("0. Back\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: add_slot(); break;
            case 2: view_doctor_slots(); break;
            case 3: update_slot(); break;
            case 4: remove_slot(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
