#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void generate_daily_report() {
    struct appointment a[1000];
    int count = load_appointments(a);
    int found = 0;
    char today[20];
    char line[200];
    char doctor_name[50];
    char patient_name[50];

    get_today_date(today);

    FILE *file = fopen("daily_report.txt", "w");
    if (file == NULL) {
        printf("Error! Couldn't create report file.\n");
        return;
    }

    fprintf(file, "DAILY APPOINTMENT REPORT - %s\n", today);
    fprintf(file, "--------------------------------------------------------------\n");
    fprintf(file, "%-6s %-8s %-22s %-22s\n", "ID", "Time", "Doctor", "Patient");
    for (int i = 0; i < count; i++) {
        if (strcmp(a[i].date, today) == 0) {
            get_doctor_name(a[i].doctor_id, doctor_name);
            get_patient_name(a[i].patient_id, patient_name);
            fprintf(file, "%-6d %-8s %-22s %-22s\n", a[i].id, a[i].time, doctor_name, patient_name);
            found++;
        }
    }
    if (found == 0) {
        fprintf(file, "No appointments scheduled for today.\n");
    }
    fprintf(file, "--------------------------------------------------------------\n");
    fprintf(file, "Total appointments today: %d\n", found);
    fclose(file);

    file = fopen("daily_report.txt", "r");
    if (file == NULL) {
        printf("Error! Couldn't read report file.\n");
        return;
    }
    printf("\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    fclose(file);

    printf("\nReport saved to daily_report.txt\n");
}

static int copy_file(char source[], char destination[]) {
    int ch;
    FILE *input = fopen(source, "r");
    if (input == NULL) {
        return 0;
    }
    FILE *output = fopen(destination, "w");
    if (output == NULL) {
        fclose(input);
        return 0;
    }
    while ((ch = fgetc(input)) != EOF) {
        fputc(ch, output);
    }
    fclose(input);
    fclose(output);
    return 1;
}

void backup_data_files() {
    char files[6][30] = {"patient_data.csv", "doctor_data.csv", "appointments.csv", "slots.csv", "health_records.csv", "activity_log.csv"};
    char backup_name[50];

    for (int i = 0; i < 6; i++) {
        sprintf(backup_name, "backup_%s", files[i]);
        if (copy_file(files[i], backup_name) == 1) {
            printf("%s backed up to %s\n", files[i], backup_name);
        } else {
            printf("%s not found, skipped.\n", files[i]);
        }
    }

    log_activity("Admin backed up data files");
    printf("Backup completed!\n");
}

void review_activity_logs() {
    char line[300];
    int found = 0;

    FILE *file = fopen("activity_log.csv", "r");
    if (file == NULL) {
        printf("No activity recorded yet!\n");
        return;
    }

    printf("\n--- ACTIVITY LOG ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
        found = 1;
    }
    fclose(file);

    if (found == 0) {
        printf("No activity recorded yet!\n");
    }
}
