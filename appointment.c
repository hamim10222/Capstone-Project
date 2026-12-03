#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

static int is_doctor_booked(int doctor_id, char date[20], char slot_time[20]) {
    struct appointment a[1000];
    int count = load_appointments(a);

    for (int i = 0; i < count; i++) {
        if (a[i].doctor_id == doctor_id && strcmp(a[i].date, date) == 0 && strcmp(a[i].time, slot_time) == 0) {
            return 1;
        }
    }
    return 0;
}

static int is_patient_booked(int patient_id, char date[20], char slot_time[20]) {
    struct appointment a[1000];
    int count = load_appointments(a);

    for (int i = 0; i < count; i++) {
        if (a[i].patient_id == patient_id && strcmp(a[i].date, date) == 0 && strcmp(a[i].time, slot_time) == 0) {
            return 1;
        }
    }
    return 0;
}

static int is_slot_available(int doctor_id, char date[20], char slot_time[20]) {
    struct Slot s[1000];
    int slot_count = load_slots(s);

    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id == doctor_id && strcmp(s[i].date, date) == 0 && strcmp(s[i].time, slot_time) == 0) {
            if (s[i].booked == 1) {
                return -1;
            }
            return 1;
        }
    }
    return 0;
}

void book_appointment(char email[50]) {
    struct Doctor d[100];
    struct Slot s[1000];
    struct appointment a;
    int patient_id = get_patient_id(email);
    int total_doctors = load_doctors(d);
    int doctor_id;
    int found = 0;
    int slot_count;
    int slot_choice;
    int slot_status;
    int available = 0;
    int today = get_today_number();
    char action[200];

    if (patient_id == 0) {
        printf("Please create your profile first (option 7).\n");
        return;
    }
    if (total_doctors == 0) {
        printf("No doctors available!\n");
        return;
    }

    show_all_doctors();
    printf("Enter Doctor ID: ");
    scanf("%d", &doctor_id);

    for (int i = 0; i < total_doctors; i++) {
        if (d[i].id == doctor_id) {
            found = 1;
        }
    }
    if (found == 0) {
        printf("Doctor not found!\n");
        return;
    }

    slot_count = load_slots(s);
    printf("\nAvailable slots for Doctor ID %d:\n", doctor_id);
    printf("%-8s %-12s %s\n", "Slot No", "Date", "Time");
    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id == doctor_id && s[i].booked == 0 && date_to_number(s[i].date) >= today) {
            printf("%-8d %-12s %s\n", i + 1, s[i].date, s[i].time);
            available++;
        }
    }
    if (available == 0) {
        printf("No available slots for this doctor.\n");
        return;
    }

    while (1) {
        printf("Choose a slot number (0 to cancel): ");
        scanf("%d", &slot_choice);
        if (slot_choice == 0) {
            printf("Booking cancelled.\n");
            return;
        }

        if (slot_choice < 1 || slot_choice > slot_count || s[slot_choice - 1].doctor_id != doctor_id) {
            printf("Rejected: this slot is not in the selected doctor's schedule. Select another slot.\n");
            continue;
        }
        if (date_to_number(s[slot_choice - 1].date) < today) {
            printf("Rejected: this date has already passed. Select another slot.\n");
            continue;
        }

        slot_status = is_slot_available(doctor_id, s[slot_choice - 1].date, s[slot_choice - 1].time);
        if (slot_status == 0) {
            printf("Rejected: this slot does not exist in the doctor's schedule. Select another slot.\n");
            continue;
        }
        if (slot_status == -1) {
            printf("Rejected: this slot is already booked. Select another slot.\n");
            continue;
        }

        if (is_doctor_booked(doctor_id, s[slot_choice - 1].date, s[slot_choice - 1].time) == 1) {
            printf("Rejected: the doctor already has an appointment at this date and time. Select another slot.\n");
            continue;
        }

        if (is_patient_booked(patient_id, s[slot_choice - 1].date, s[slot_choice - 1].time) == 1) {
            printf("Rejected: you already have an appointment at this date and time. Select another slot.\n");
            continue;
        }

        break;
    }

    a.id = get_next_id("appointments.csv");
    a.patient_id = patient_id;
    a.doctor_id = doctor_id;
    strcpy(a.date, s[slot_choice - 1].date);
    strcpy(a.time, s[slot_choice - 1].time);

    FILE *file = fopen("appointments.csv", "a");
    if (file == NULL) {
        printf("Error! Couldn't open file.\n");
        return;
    }
    fprintf(file, "%d,%d,%d,%s,%s\n", a.id, a.patient_id, a.doctor_id, a.date, a.time);
    fclose(file);

    s[slot_choice - 1].booked = 1;
    if (save_slots(s, slot_count) == 0) {
        
        struct appointment all[1000];
        int total = load_appointments(all);
        if (total > 0 && all[total - 1].id == a.id) {
            save_appointments(all, total - 1);
        }
        printf("Error! Could not update the slot. Booking was not completed.\n");
        return;
    }

    appointment_count++;
    sprintf(action, "Patient ID %d booked appointment %d with Doctor ID %d on %s at %s", patient_id, a.id, doctor_id, a.date, a.time);
    log_activity(action);

    printf("\nAppointment booked successfully!\n");
    printf("Appointment ID: %d\n", a.id);
    printf("Date: %s\n", a.date);
    printf("Time: %s\n", a.time);
}

static int cancel_appointment_by_id(int appointment_id, int patient_id, char cancelled_by[]) {
    struct appointment a[1000];
    struct Slot s[1000];
    int count = load_appointments(a);
    int slot_count;
    int index = -1;
    char confirm;
    char action[200];

    for (int i = 0; i < count; i++) {
        if (a[i].id == appointment_id && (patient_id == 0 || a[i].patient_id == patient_id)) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Appointment not found!\n");
        return 0;
    }

    printf("Confirm cancellation of appointment %d on %s at %s? (y/n): ", a[index].id, a[index].date, a[index].time);
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Appointment kept.\n");
        return 0;
    }

    slot_count = load_slots(s);
    for (int i = 0; i < slot_count; i++) {
        if (s[i].doctor_id == a[index].doctor_id && strcmp(s[i].date, a[index].date) == 0 && strcmp(s[i].time, a[index].time) == 0) {
            s[i].booked = 0;
            break;
        }
    }
    save_slots(s, slot_count);

    sprintf(action, "%s cancelled appointment %d (Patient ID %d, Doctor ID %d) on %s at %s", cancelled_by, a[index].id, a[index].patient_id, a[index].doctor_id, a[index].date, a[index].time);

    for (int i = index; i < count - 1; i++) {
        a[i] = a[i + 1];
    }
    save_appointments(a, count - 1);

    log_activity(action);
    printf("Appointment cancelled and slot released.\n");
    return 1;
}

static int show_patient_appointments(int patient_id, int upcoming) {
    struct appointment a[1000];
    int count = load_appointments(a);
    int today = get_today_number();
    int found = 0;
    char doctor_name[50];

    for (int i = 0; i < count; i++) {
        int is_upcoming = date_to_number(a[i].date) >= today;
        if (a[i].patient_id == patient_id && is_upcoming == upcoming) {
            if (found == 0) {
                printf("%-6s %-25s %-12s %s\n", "ID", "Doctor", "Date", "Time");
            }
            get_doctor_name(a[i].doctor_id, doctor_name);
            printf("%-6d %-25s %-12s %s\n", a[i].id, doctor_name, a[i].date, a[i].time);
            found++;
        }
    }
    return found;
}

void cancel_appointment(char email[50]) {
    int patient_id = get_patient_id(email);
    int appointment_id;
    char cancelled_by[50];

    if (patient_id == 0) {
        printf("Please create your profile first (option 7).\n");
        return;
    }

    printf("\n--- YOUR UPCOMING APPOINTMENTS ---\n");
    if (show_patient_appointments(patient_id, 1) == 0) {
        printf("No upcoming appointments to cancel.\n");
        return;
    }

    printf("Enter Appointment ID to cancel (0 to go back): ");
    scanf("%d", &appointment_id);
    if (appointment_id == 0) {
        return;
    }
    sprintf(cancelled_by, "Patient ID %d", patient_id);
    cancel_appointment_by_id(appointment_id, patient_id, cancelled_by);
}

static void show_upcoming_appointments() {
    struct appointment a[1000];
    int count = load_appointments(a);
    int today = get_today_number();
    int found = 0;
    char doctor_name[50];
    char patient_name[50];

    for (int i = 0; i < count; i++) {
        if (date_to_number(a[i].date) >= today) {
            if (found == 0) {
                printf("\n%-6s %-22s %-22s %-12s %s\n", "ID", "Patient", "Doctor", "Date", "Time");
            }
            get_patient_name(a[i].patient_id, patient_name);
            get_doctor_name(a[i].doctor_id, doctor_name);
            printf("%-6d %-22s %-22s %-12s %s\n", a[i].id, patient_name, doctor_name, a[i].date, a[i].time);
            found++;
        }
    }
    if (found == 0) {
        printf("No upcoming appointments found!\n");
    }
}

void admin_cancel_appointment() {
    int appointment_id;

    show_upcoming_appointments();
    printf("Enter Appointment ID to cancel (0 to go back): ");
    scanf("%d", &appointment_id);
    if (appointment_id == 0) {
        return;
    }
    cancel_appointment_by_id(appointment_id, 0, "Admin");
}

void view_appointment_history(char email[50]) {
    int patient_id = get_patient_id(email);

    if (patient_id == 0) {
        printf("Please create your profile first (option 7).\n");
        return;
    }

    printf("\n--- UPCOMING APPOINTMENTS ---\n");
    if (show_patient_appointments(patient_id, 1) == 0) {
        printf("No upcoming appointments.\n");
    }

    printf("\n--- PAST APPOINTMENTS ---\n");
    if (show_patient_appointments(patient_id, 0) == 0) {
        printf("No past appointments.\n");
    }
}
