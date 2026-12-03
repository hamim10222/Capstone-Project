#ifndef COMMON_H
#define COMMON_H

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

extern int patient_count;
extern int doctor_count;
extern int appointment_count;

typedef struct Patient {
    int id;
    char email[50];
    char name[50];
    int age;
    char phone[20];
} patients;

typedef struct Doctor {
    int id;
    char email[50];
    char name[50];
    char specialization[50];
    char phone[20];
    char appointment_time[20];
}doctors;

typedef struct appointment {
    int id;
    int patient_id;
    int doctor_id;
    char date[20];
    char time[20];
}appointments;

typedef struct Slot {
    int doctor_id;
    char date[20];
    char time[20];
    int booked;
}slots;

struct patient_auth {
    char email[50];
    char password[20];
    char security_answer[100];
};

struct doctor_auth{
    char email[50];
    char password[20];
    char security_answer[100];
};

struct admin_auth{
    char email[50];
    char password[20];
    char security_answer[100];
};

int date_to_number(char date[20]);
int get_today_number();
void get_today_date(char today[20]);
void get_current_time(char current_time[20]);
void to_lower_case(char text[], char lower[]);
void get_masked_password(char password[], int max_len);
void encrypt_password(char password[], char encrypted[]);
void log_activity(char action[]);
int valid_email(char email[50]);
int valid_email_admin(char email[50]);
int valid_password(char password[20]);
int valid_phone(char phone[20]);
int valid_date(char date[20]);
int valid_time(char slot_time[20]);

int get_next_id(char filename[]);
int load_patients(struct Patient p[]);
void save_patients(struct Patient p[], int count);
int load_doctors(struct Doctor d[]);
void save_doctors(struct Doctor d[], int count);
int load_slots(struct Slot s[]);
int save_slots(struct Slot s[], int count);
int load_appointments(struct appointment a[]);
int save_appointments(struct appointment a[], int count);
int get_patient_id(char email[50]);
int get_doctor_id(char email[50]);
void get_patient_name(int id, char name[50]);
void get_doctor_name(int id, char name[50]);

void patient_access();
void doctor_access();
void admin_access();

void patient_portal(char email[50]);

void create_patient_profile(char email[50]);
void view_patient_profile(char email[50]);

void doctor_portal(char email[50]);

void view_doctor_schedule(int doctor_id);
void view_patient_details_for_doctor(int doctor_id);

void book_appointment(char email[50]);
void cancel_appointment(char email[50]);
void admin_cancel_appointment();
void view_appointment_history(char email[50]);

void manage_doctor_schedule();

void show_all_doctors();
void add_new_doctor();
void manage_doctor_records();

void manage_patient_records();

void generate_daily_report();
void backup_data_files();
void review_activity_logs();

void admin_portal();

#endif
