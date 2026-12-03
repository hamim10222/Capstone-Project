#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<conio.h>
#include "common.h"

int date_to_number(char date[20]) {
    int day, month, year;
    if (sscanf(date, "%d-%d-%d", &day, &month, &year) != 3) {
        return 0;
    }
    return year * 10000 + month * 100 + day;
}

int get_today_number() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    return (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
}

void get_today_date(char today[20]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(today, 20, "%d-%m-%Y", t);
}

void get_current_time(char current_time[20]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(current_time, 20, "%H:%M", t);
}

void to_lower_case(char text[], char lower[]) {
    int i = 0;
    while (text[i] != '\0') {
        lower[i] = tolower((unsigned char)text[i]);
        i++;
    }
    lower[i] = '\0';
}

void get_masked_password(char password[], int max_len) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();

        if (ch == 13 || ch == 10) {
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < max_len - 1) {
            password[i++] = ch;
            printf("*");
        }
    }
}

void encrypt_password(char password[], char encrypted[]) {
    unsigned long hash = 5381;
    int i = 0;
    while (password[i] != '\0') {
        hash = ((hash << 5) + hash) + password[i];
        i++;
    }
    sprintf(encrypted, "%lx", hash);
}

void log_activity(char action[]) {
    char today[20];
    get_today_date(today);
    FILE *file = fopen("activity_log.csv", "a");
    if (file == NULL) {
        return;
    }
    fprintf(file, "%s,%s\n", today, action);
    fclose(file);
}

int valid_email(char email[50]) {

    if (strstr(email, "@gmail.com") != NULL) {
        return 1;
    }
    return 0;
}

int valid_email_admin(char email[50]) {

    if (strstr(email, "@life.clinic.bd") != NULL) {
        return 1;
    }
    return 0;
}

int valid_password(char password[20]) {
    int length = strlen(password);
    if (length < 6) {
        return 0;
    }
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            has_upper = 1;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            has_lower = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            has_digit = 1;
        } else if(password[i]>=33 && password[i]<127){
            has_special = 1;
        }
    }
    if(has_upper && has_lower && has_digit && has_special){
        return 1;
    }
    return 0;
}

int valid_phone(char phone[20]) {
    int length = strlen(phone);
    if (length < 10 || length > 15) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isdigit((unsigned char)phone[i])) {
            return 0;
        }
    }
    return 1;
}

int valid_date(char date[20]) {
    int day, month, year;
    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10) {
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (date[i] != '-') {
                return 0;
            }
        } else if (!isdigit((unsigned char)date[i])) {
            return 0;
        }
    }
    sscanf(date, "%d-%d-%d", &day, &month, &year);
    if (year < 2000 || year > 2100) {
        return 0;
    }
    if (month < 1 || month > 12) {
        return 0;
    }
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        days_in_month[1] = 29;
    }
    if (day < 1 || day > days_in_month[month - 1]) {
        return 0;
    }
    return 1;
}

int valid_time(char slot_time[20]) {
    int hour, minute;

    if (strlen(slot_time) != 5 || slot_time[2] != ':') {
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 2 && !isdigit((unsigned char)slot_time[i])) {
            return 0;
        }
    }
    sscanf(slot_time, "%d:%d", &hour, &minute);
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return 0;
    }
    return 1;
}
