#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

void create_patient_profile(char email[50]) {

    struct Patient p;

    if (get_patient_id(email) != 0) {
        printf("You already have a profile!\n");
        return;
    }

    printf("\nEnter your name: ");
    getchar();
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = '\0';
    if (strlen(p.name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter your age: ");
    scanf("%d", &p.age);
    if (p.age < 1 || p.age > 120) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter your phone number: ");
    scanf("%19s", p.phone);
    if (!valid_phone(p.phone)) {
        printf("Invalid phone number! Use digits only (10-15 digits).\n");
        return;
    }

    p.id = get_next_id("patient_data.csv");
    strcpy(p.email, email);

    FILE *file = fopen("patient_data.csv", "a");

    if(file == NULL) {
        printf("Error! Couldn't open file\n");
        return;
    }

    fprintf(file, "%d,%s,%s,%d,%s\n", p.id, p.email, p.name, p.age, p.phone);

    fclose(file);

    patient_count++;

    printf("Patient profile created successfully!\n");
    printf("Your Patient ID: %d\n", p.id);
}

void view_patient_profile(char email[50]) {

    struct Patient p;

    FILE *file = fopen("patient_data.csv", "r");

    if(file == NULL) {
        printf("No patient data found!\n");
        return;
    }

    int found = 0;

   while(fscanf(file, "%d,%[^,],%[^,],%d,%[^\n]\n", &p.id, p.email, p.name, &p.age, p.phone) == 5) {

    if(strcmp(email, p.email) == 0) {

        printf("\n--- MY PROFILE ---\n");
        printf("Patient ID: %d\n", p.id);
        printf("Email: %s\n", p.email);
        printf("Name: %s\n", p.name);
        printf("Age: %d\n", p.age);
        printf("Phone: %s\n", p.phone);

        found = 1;
        break;
    }
    }

    fclose(file);

    if(found == 0) {
        printf("Patient profile not found!\n");
    }
}
