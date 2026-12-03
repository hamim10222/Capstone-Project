#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include "common.h"

static int email_exists(char filename[], char email[50]) {
    char stored_email[50];
    char stored_password[20];
    char stored_security_answer[100];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }
    while (fscanf(file, "%[^,],%[^,],%[^\n]\n", stored_email, stored_password, stored_security_answer) == 3) {
        if (strcmp(email, stored_email) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

static void patient_register(){
    char email[50];
    char password[20];
    char confirm_password[20];
    char encrypted_password[20];
    char security_answer[100];
    printf("Enter email(@gmail.com):");
    scanf("%s",email);
    getchar();
    if(!valid_email(email)){
        printf("Invalid email format. Please use a valid Gmail address.\n");
        return;
    }
    if(email_exists("patient_auth.csv", email)){
        printf("This email is already registered. Please login.\n");
        return;
    }
    printf("Enter a strong password:");
    get_masked_password(password, 20);
    if(!valid_password(password)){
        printf("Weak password. Please use a strong password with at least 6 characters, including uppercase, lowercase, digit, and special character.\n");
        return;
    }

    printf("Confirm password:");
    get_masked_password(confirm_password, 20);
    printf("Security Question: What is your favorite color?\n");
    printf("Answer:");
    scanf("%s",security_answer);
    getchar();
    if(strcmp(password, confirm_password) != 0){
        printf("Passwords do not match.\n");
        return;
    }

    encrypt_password(password, encrypted_password);

    FILE *file=fopen("patient_auth.csv","a");
    if(file==NULL){
        printf("No data found!");
        return;
    }
    fprintf(file,"%s,%s,%s\n",email,encrypted_password,security_answer);
    fclose(file);
    printf("Registration Successfull\nPlease login\n");
}

static int patient_login(char logged_email[50]){
    char email[50];
    char password[20];
    char encrypted_password[20];
    char stored_email[50];
    char stored_password[20];
    char security_answer[100];
    printf("Enter email(@gmail.com):");
    scanf("%s",email);
    getchar();
    printf("Enter password:");
    get_masked_password(password, 20);
    encrypt_password(password, encrypted_password);
    FILE *file=fopen("patient_auth.csv","r");
    if(file==NULL){
        printf("No data found!");
        return 0;
    }
    while(fscanf(file,"%[^,],%[^,],%[^\n]\n",stored_email,stored_password,security_answer)==3){
        int compare_email=strcmp(email,stored_email);
        int compare_password=strcmp(encrypted_password,stored_password);
        if(compare_email==0 && compare_password==0){
            printf("Login Successful!\n");
            strcpy(logged_email, email);
             fclose(file);
            return 1;

        }
    }
   fclose(file);
    return 0;
}

static int security_q_verification_patient(char email[50], char answer[100]) {
    char stored_email[50];
    char stored_password[20];
    char stored_security_answer[100];
    FILE *file = fopen("patient_auth.csv", "r");
    if (file == NULL) {
        printf("No data found!\n");
        return 0;
    }
    while (fscanf(file, "%[^,],%[^,],%[^\n]\n", stored_email, stored_password, stored_security_answer) == 3) {
        if (strcmp(email, stored_email) == 0 && strcmp(answer, stored_security_answer) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

static int update_password_patient(char email[50]) {

    struct patient_auth p[1000];

    int count = 0;
    int found = 0;

    char new_password[20];
    char confirm_password[20];
    char encrypted_password[20];

    FILE *file = fopen("patient_auth.csv", "r");

    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }

    while (count < 1000 && fscanf(file, "%[^,],%[^,],%[^\n]\n", p[count].email, p[count].password,p[count].security_answer) == 3) {

        if (strcmp(email, p[count].email) == 0) {
            found = 1;
        }

        count++;
    }

    fclose(file);

    if (!found) {
        printf("Patient not found!\n");
        return 0;
    }
    printf("Enter a new strong password: ");
    get_masked_password(new_password, 20);

    if (!valid_password(new_password)) {
        printf("Weak password!\n");
        return 0;
    }

    printf("Confirm new password: ");
    get_masked_password(confirm_password, 20);

    if (strcmp(new_password, confirm_password) != 0) {
        printf("Passwords do not match!\n");
        return 0;
    }

    encrypt_password(new_password, encrypted_password);

    for (int i = 0; i < count; i++) {

        if (strcmp(email, p[i].email) == 0) {

            strcpy(p[i].password, encrypted_password);
            break;
        }
    }

    file = fopen("patient_auth.csv", "w");

    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {

        fprintf(file, "%s,%s,%s\n",
                p[i].email,
                p[i].password,
                p[i].security_answer);
    }

    fclose(file);

    printf("Password reset successful!\n");
    return 1;
}

static void doctor_register(){
    char email[50];
    char password[20];
    char confirm_password[20];
    char encrypted_password[20];
    char security_answer[100];
    printf("Enter email(@gmail.com):");
    scanf("%s",email);
    getchar();
    if(!valid_email(email)){
        printf("Invalid email format. Please use a valid Gmail address.\n");
        return;
    }
    if(email_exists("doctor_auth.csv", email)){
        printf("This email is already registered. Please login.\n");
        return;
    }
    printf("Enter a strong password:");
    get_masked_password(password, 20);

    printf("Confirm password:");
    get_masked_password(confirm_password, 20);

    printf("Security Question: What is your most hated disease?\n");
    printf("Answer:");
    scanf("%s",security_answer);
    getchar();
    if(strcmp(password, confirm_password) != 0){
        printf("Passwords do not match.\n");
        return;
    }
    if(!valid_password(password)){
        printf("Weak password. Please use a strong password with at least 6 characters, including uppercase, lowercase, digit, and special character.\n");
        return;
    }
    encrypt_password(password, encrypted_password);
    FILE *file=fopen("doctor_auth.csv","a");
    if(file==NULL){
        printf("No data found!");
        return;
    }
    fprintf(file,"%s,%s,%s\n",email,encrypted_password,security_answer);
    fclose(file);
    printf("Registration Successfull\nPlease login\n");
}

static int doctor_login(char logged_email[50]){
    char email[50];
    char password[20];
    char encrypted_password[20];
    char stored_email[50];
    char stored_password[20];
    char stored_security_answer[100];
    printf("Enter email(@gmail.com):");
    scanf("%s",email);
    getchar();
    printf("Enter password:");
    get_masked_password(password, 20);
    encrypt_password(password, encrypted_password);
    FILE *file=fopen("doctor_auth.csv","r");
    if(file==NULL){
        printf("No data found!");
        return 0;
    }
    while(fscanf(file,"%[^,],%[^,],%[^\n]\n",stored_email,stored_password,stored_security_answer)==3){
        int compare_email=strcmp(email,stored_email);
        int compare_password=strcmp(encrypted_password,stored_password);
        if(compare_email==0 && compare_password==0){
            printf("Login Successful!\n");
            strcpy(logged_email, email);
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    printf("Login failed. Please try again.\n");
    return 0;
}

static int security_q_verification_doctor(char email[50], char answer[100]) {
    char stored_email[50];
    char stored_password[20];
    char stored_security_answer[100];
    FILE *file = fopen("doctor_auth.csv", "r");
    if (file == NULL) {
        printf("No data found!\n");
        return 0;
    }
    while (fscanf(file, "%[^,],%[^,],%[^\n]\n", stored_email, stored_password, stored_security_answer) == 3) {
        if (strcmp(email, stored_email) == 0 && strcmp(answer, stored_security_answer) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

static int update_password_doctor(char email[50]) {

    struct doctor_auth d[1000];

    int count = 0;
    int found = 0;

    char new_password[20];
    char confirm_password[20];
    char encrypted_password[20];

    FILE *file = fopen("doctor_auth.csv", "r");

    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }

    while (count < 1000 && fscanf(file, "%[^,],%[^,],%[^\n]\n", d[count].email,d[count].password, d[count].security_answer) == 3) {

        if (strcmp(email, d[count].email) == 0) {
            found = 1;
        }

        count++;
    }

    fclose(file);

    if (!found) {
        printf("Doctor not found!\n");
        return 0;
    }
    printf("Enter a new strong password: ");
    get_masked_password(new_password, 20);

    if (!valid_password(new_password)) {
        printf("Weak password!\n");
        return 0;
    }

    printf("Confirm new password: ");
    get_masked_password(confirm_password, 20);

    if (strcmp(new_password, confirm_password) != 0) {
        printf("Passwords do not match!\n");
        return 0;
    }

    encrypt_password(new_password, encrypted_password);

    for (int i = 0; i < count; i++) {

        if (strcmp(email, d[i].email) == 0) {

            strcpy(d[i].password, encrypted_password);
            break;
        }
    }

    file = fopen("doctor_auth.csv", "w");

    if (file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {

        fprintf(file, "%s,%s,%s\n",d[i].email,d[i].password,d[i].security_answer);
    }

    fclose(file);

    printf("Password reset successful!\n");
    return 1;
}

static void admin_register(){
    char email[50];
    char password[20];
    char confirm_password[20];
    char encrypted_password[20];
    char security_answer[100];
    printf("Enter email(@life.clinic.bd):");
    scanf("%s",email);
    getchar();
    if(!valid_email_admin(email)){
        printf("Invalid email format. Please use a valid clinic email (@life.clinic.bd).\n");
        return;
    }
    if(email_exists("admin_auth.csv", email)){
        printf("This email is already registered. Please login.\n");
        return;
    }
    printf("Enter a strong password:");
    get_masked_password(password, 20);
    if(!valid_password(password)){
        printf("Weak password. Please use a strong password with at least 6 characters, including uppercase, lowercase, digit, and special character.\n");
        return;
    }

    printf("Confirm password:");
    get_masked_password(confirm_password, 20);

    if(strcmp(password, confirm_password) != 0){
        printf("Passwords do not match.\n");
        return;
    }
         printf("Enter security answer.\nWhat is your favourite hobby:");
        scanf("%s",security_answer);
        getchar();
    encrypt_password(password, encrypted_password);
    FILE *file=fopen("admin_auth.csv","a");
    if(file==NULL){
        printf("No data found!");
        return;
    }
    fprintf(file,"%s,%s,%s\n",email,encrypted_password,security_answer);
    fclose(file);
    printf("Registration Successfull\nPlease login\n");
}

static int admin_login(){
    char email[50];
    char password[20];
    char encrypted_password[20];
    char stored_email[50];
    char stored_password[20];
    char stored_security_answer[100];
    printf("Enter email(@life.clinic.bd):");
    scanf("%s",email);
    getchar();
    printf("Enter password:");
    get_masked_password(password, 20);
    encrypt_password(password, encrypted_password);
    FILE *file=fopen("admin_auth.csv","r");
    if(file==NULL){
        printf("No data found!");
        return 0;
    }
    while(fscanf(file,"%[^,],%[^,],%[^\n]\n",stored_email,stored_password,stored_security_answer)==3){
        int compare_email=strcmp(email,stored_email);
        int compare_password=strcmp(encrypted_password,stored_password);
        if(compare_email==0 && compare_password==0){
            printf("Login Successful!\n");
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    printf("Login failed. Please try again.\n");
    return 0;
}

static int security_q_verification_admin(char email[50], char answer[100]) {

    char stored_email[50];
    char stored_password[20];
    char stored_answer[100];

    FILE *file = fopen("admin_auth.csv", "r");

    if(file == NULL) {
        printf("No data found!\n");
        return 0;
    }

    while(fscanf(file, "%[^,],%[^,],%[^\n]\n", stored_email, stored_password, stored_answer) == 3) {

        if(strcmp(email, stored_email) == 0 && strcmp(answer, stored_answer) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

static int update_password_admin(char email[50]) {

    struct admin_auth a[3];
 int count = 0;
    int found = 0;

    FILE *file = fopen("admin_auth.csv", "r");

    if(file == NULL) {
        printf("No data found!\n");
        return 0;
    }

    while(count < 3 && fscanf(file, "%[^,],%[^,],%[^\n]\n", a[count].email,a[count].password,a[count].security_answer) == 3) {

        if(strcmp(email, a[count].email) == 0) {
            found = 1;
        }

        count++;
    }

    fclose(file);

    if(found == 0) {
        printf("Admin account not found!\n");
        return 0;
    }

    char new_password[20];
    char confirm_password[20];
    char encrypted_password[20];

    printf("Enter a new strong password: ");
    get_masked_password(new_password, 20);

    if(!valid_password(new_password)) {
        printf("Weak password!\n");
        return 0;
    }

    printf("Confirm new password: ");
    get_masked_password(confirm_password, 20);

    if(strcmp(new_password, confirm_password) != 0) {
        printf("Password does not match!\n");
        return 0;
    }

    encrypt_password(new_password, encrypted_password);

    for(int i = 0; i < count; i++) {

        if(strcmp(email, a[i].email) == 0) {
            strcpy(a[i].password, encrypted_password);
            break;
        }
    }

    file = fopen("admin_auth.csv", "w");

    if(file == NULL) {
        printf("File opening failed!\n");
        return 0;
    }

    for(int i = 0; i < count; i++) {

        fprintf(file, "%s,%s,%s\n",a[i].email,a[i].password,a[i].security_answer);
    }

    fclose(file);

    return 1;
}

void patient_access() {
    int attempts = 0;
    int patient_choice;
    char logged_email[50];

    printf("choose an option:\n");
    printf("1. Register\n");
    printf("2. Login\n");
    scanf("%d", &patient_choice);
    if(patient_choice == 1) {
        patient_register();
    }
    else if(patient_choice == 2) {

        while(attempts < 3) {
            if(patient_login(logged_email) == 1) {
                patient_portal(logged_email);
                break;
            } else {
                attempts++;
                printf("Login failed. Please try again. Attempts left: %d\n", 3 - attempts);
            }
        }

        if(attempts == 3) {
            char patient_email[50];
            char security_answer[100];
            printf("Too many failed attempts. Reset your password.\n");
            printf("Enter your registered email: ");
            scanf("%s", patient_email);
            printf("Enter your security answer: ");
            scanf("%s", security_answer);
            if(security_q_verification_patient(patient_email, security_answer) == 1) {
                if(update_password_patient(patient_email) == 1) {
                    printf("Password updated successfully.\n");

                    if(patient_login(logged_email) == 1) {
                        patient_portal(logged_email);
                    } else {
                        printf("Login failed after password reset. Please try again later.\n");
                    }
                }
            } else {
                printf("Security answer verification failed.\n");
            }
        }

    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

void doctor_access() {
    int attempts = 0;
    int doctor_choice;
    char logged_email[50];

    printf("choose an option:\n");
    printf("1. Register\n");
    printf("2. Login\n");
    scanf("%d", &doctor_choice);
    if(doctor_choice == 1) {
        doctor_register();
    }
    else if(doctor_choice == 2) {

        while(attempts < 3) {
            if(doctor_login(logged_email) == 1) {
                doctor_portal(logged_email);
                break;
            } else {
                attempts++;
                printf("Login failed. Please try again. Attempts left: %d\n", 3 - attempts);
            }
        }

        if(attempts == 3) {
            char doctor_email[50];
            char security_answer[100];
            printf("Too many failed attempts. Reset your password.\n");
            printf("Enter your registered email: ");
            scanf("%s", doctor_email);
            printf("Enter your security answer: ");
            scanf("%s", security_answer);
            if(security_q_verification_doctor(doctor_email, security_answer) == 1) {
                if(update_password_doctor(doctor_email) == 1) {
                    printf("Password updated successfully.\n");

                    if(doctor_login(logged_email) == 1) {
                        doctor_portal(logged_email);
                    } else {
                        printf("Login failed after password reset. Please try again later.\n");
                    }
                }
            } else {
                printf("Security answer verification failed.\n");
            }
        }

    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

void admin_access() {
    int attempts = 0;
    int admin_choice;

    printf("choose an option:\n");
    printf("1. Register\n");
    printf("2. Login\n");
    scanf("%d", &admin_choice);
    if(admin_choice == 1) {
        admin_register();
    }
    else if(admin_choice == 2) {

        while(attempts < 3) {
            if(admin_login() == 1) {
                admin_portal();
                break;
            } else {
                attempts++;
                printf("Login failed. Please try again. Attempts left: %d\n", 3 - attempts);
            }
        }

        if(attempts == 3) {
            char admin_email[50];
            char security_answer[100];
            printf("Too many failed attempts. Reset your password.\n");
            printf("Enter your registered email: ");
            scanf("%s", admin_email);
            printf("Enter your security answer: ");
            scanf("%s", security_answer);
            if(security_q_verification_admin(admin_email, security_answer) == 1) {
                if(update_password_admin(admin_email) == 1) {
                    printf("Password updated successfully.\n");

                    if(admin_login() == 1) {
                        admin_portal();
                    } else {
                        printf("Login failed after password reset. Please try again later.\n");
                    }
                }
            } else {
                printf("Security answer verification failed.\n");
            }
        }

    } else {
        printf("Invalid choice. Please try again.\n");
    }
}
