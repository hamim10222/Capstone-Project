#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "common.h"
#include "health_tools.h"

static void clear_input() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_line(char text[], int size) {
    int length;
    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        clear_input();
    }
    return 1;
}

static int parse_number(char text[], double *value) {
    char *end;
    if (strlen(text) == 0) {
        return 0;
    }
    *value = strtod(text, &end);
    while (*end == ' ' || *end == '\t') {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }
    return 1;
}

static int read_number(char prompt[], double *value) {
    char line[100];
    printf("%s", prompt);
    if (read_line(line, sizeof(line)) == 0) {
        return -1;
    }
    return parse_number(line, value);
}

static int read_whole(char prompt[], int *value) {
    double number;
    int status = read_number(prompt, &number);
    if (status != 1) {
        return status;
    }
    if (!(number >= -1000000 && number <= 1000000)) {
        return 0;
    }
    if (number != (double)(int)number) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

static int get_patient_age(int patient_id) {
    struct Patient p[1000];
    int count = load_patients(p);
    for (int i = 0; i < count; i++) {
        if (p[i].id == patient_id) {
            return p[i].age;
        }
    }
    return 0;
}

static int next_record_id() {
    FILE *file = fopen("health_records.csv", "r");
    char line[200];
    int id;
    int max_id = 0;
    if (file == NULL) {
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d", &id) == 1 && id > max_id) {
            max_id = id;
        }
    }
    fclose(file);
    return max_id + 1;
}

static int parse_health_line(char line[], struct HealthRecord *r) {
    int fields = sscanf(line, "%d,%d,%9[^,],%19[^,],%19[^,],%9[^,],%19[^,],%19[^\n]", &r->id, &r->patient_id, r->type, r->value1, r->value2, r->unit, r->date, r->time);
    if (fields != 8) {
        return 0;
    }
    return 1;
}

static int save_health_record(int patient_id, char type[], char value1[], char value2[], char unit[]) {
    struct HealthRecord r;
    FILE *file;

    r.id = next_record_id();
    r.patient_id = patient_id;
    snprintf(r.type, sizeof(r.type), "%s", type);
    snprintf(r.value1, sizeof(r.value1), "%s", value1);
    snprintf(r.value2, sizeof(r.value2), "%s", value2);
    snprintf(r.unit, sizeof(r.unit), "%s", unit);
    get_today_date(r.date);
    get_current_time(r.time);

    file = fopen("health_records.csv", "a");
    if (file == NULL) {
        printf("Error! Couldn't open file. The record was not saved.\n");
        return 0;
    }
    if (fprintf(file, "%d,%d,%s,%s,%s,%s,%s,%s\n", r.id, r.patient_id, r.type, r.value1, r.value2, r.unit, r.date, r.time) < 0) {
        printf("Error! Couldn't write to file. The record may not be saved.\n");
        fclose(file);
        return 0;
    }
    if (fclose(file) != 0) {
        printf("Error! Couldn't finish writing the file. The record may not be saved.\n");
        return 0;
    }
    return 1;
}

static double convert_temperature(double value, char unit[]) {
    if (strcmp(unit, "C") == 0) {
        return value * 9.0 / 5.0 + 32.0;
    }
    return (value - 32.0) * 5.0 / 9.0;
}

static void bmi_calculator(int patient_id) {
    double height_cm;
    double weight_kg;
    double height_m;
    double bmi;
    int status;
    int age = get_patient_age(patient_id);

    printf("\n--- BMI CALCULATOR ---\n");
    status = read_number("Enter height in centimetres (50 to 250): ", &height_cm);
    if (status == -1) {
        return;
    }
    if (status == 0 || !(height_cm >= 50 && height_cm <= 250)) {
        printf("Invalid height! Enter a number between 50 and 250.\n");
        return;
    }
    status = read_number("Enter weight in kilograms (3 to 500): ", &weight_kg);
    if (status == -1) {
        return;
    }
    if (status == 0 || !(weight_kg >= 3 && weight_kg <= 500)) {
        printf("Invalid weight! Enter a number between 3 and 500.\n");
        return;
    }

    height_m = height_cm / 100.0;
    bmi = weight_kg / (height_m * height_m);
    if (bmi < 5 || bmi > 100) {
        printf("These values do not give a realistic BMI. Please check your height and weight.\n");
        return;
    }

    printf("\nYour BMI is %.2f\n", bmi);
    printf("BMI is a number calculated from height and weight (weight in kg divided by height in metres squared).\n");
    printf("It is a screening measure only. It does not measure body fat and it is not a diagnosis.\n");
    printf("Age on your profile: %d\n", age);

    if (age < 20) {
        printf("Adult BMI categories are not used for people under 20.\n");
        printf("For children and teenagers, BMI is compared with age and sex charts. Please ask a doctor to interpret your result.\n");
    } else {
        printf("\nGeneral adult BMI ranges (age 20 and over):\n");
        printf("  Below 18.5     Underweight\n");
        printf("  18.5 to 24.9   Healthy weight\n");
        printf("  25.0 to 29.9   Overweight\n");
        printf("  30.0 and above Obesity\n");
        if (bmi < 18.5) {
            printf("Your BMI is in the underweight range.\n");
        } else if (bmi < 25.0) {
            printf("Your BMI is in the healthy weight range.\n");
        } else if (bmi < 30.0) {
            printf("Your BMI is in the overweight range.\n");
        } else {
            printf("Your BMI is in the obesity range.\n");
        }
        printf("These ranges are a general guide. Some guidelines use different values for South Asian adults.\n");
        printf("Please talk to a doctor about what your BMI means for you.\n");
    }
}

static void heart_rate_calculator() {
    int beats;
    double duration;
    double bpm;
    int status;

    printf("\n--- HEART RATE CALCULATOR ---\n");
    printf("Count the pulse beats you feel for a set time, for example 15 or 30 or 60 seconds.\n");
    status = read_whole("Enter the number of beats counted (0 to 2000): ", &beats);
    if (status == -1) {
        return;
    }
    if (status == 0 || beats < 0 || beats > 2000) {
        printf("Invalid number of beats! Enter a whole number between 0 and 2000.\n");
        return;
    }
    status = read_number("Enter the duration in seconds (1 to 600): ", &duration);
    if (status == -1) {
        return;
    }
    if (status == 0 || !(duration >= 1 && duration <= 600)) {
        printf("Invalid duration! Enter a number between 1 and 600.\n");
        return;
    }

    bpm = ((double)beats / duration) * 60.0;
    if (bpm > 300) {
        printf("This result is not possible for a pulse count. Please count again.\n");
        return;
    }

    printf("\nYour calculated pulse rate is %.1f BPM\n", bpm);
    if (beats == 0) {
        printf("No beats were counted. Please check that you are feeling your pulse correctly and try again.\n");
    }
    printf("This is a calculated pulse rate from your own count. It is not a diagnosis of heart health.\n");
    printf("If you feel unwell or worried, please contact a doctor.\n");
}

static int read_temperature(double *value, char unit[]) {
    int unit_choice;
    int status;
    double minimum;
    double maximum;

    printf("1. Celsius\n");
    printf("2. Fahrenheit\n");
    status = read_whole("Select unit: ", &unit_choice);
    if (status != 1 || (unit_choice != 1 && unit_choice != 2)) {
        printf("Invalid unit! Choose 1 or 2.\n");
        return 0;
    }
    if (unit_choice == 1) {
        strcpy(unit, "C");
        minimum = 30;
        maximum = 45;
    } else {
        strcpy(unit, "F");
        minimum = 86;
        maximum = 113;
    }
    status = read_number("Enter the temperature reading: ", value);
    if (status != 1 || !(*value >= minimum && *value <= maximum)) {
        printf("Invalid temperature! For this unit enter a value between %.0f and %.0f.\n", minimum, maximum);
        return 0;
    }
    return 1;
}

static void temperature_record(int patient_id) {
    int choice;
    int status;
    double value;
    double converted;
    char unit[10];
    char value_text[20];

    do {
        printf("\n--- BODY TEMPERATURE ---\n");
        printf("1. Record Temperature\n");
        printf("2. Convert Temperature\n");
        printf("0. Back\n");
        status = read_whole("Select an option: ", &choice);
        if (status == -1) {
            return;
        }
        if (status == 0) {
            printf("Invalid choice. Please try again.\n");
            choice = -1;
            continue;
        }

        switch(choice) {
            case 1:
                printf("Get your reading from a thermometer. This system cannot measure temperature.\n");
                if (read_temperature(&value, unit) == 1) {
                    snprintf(value_text, sizeof(value_text), "%g", value);
                    if (save_health_record(patient_id, "TEMP", value_text, "-", unit) == 1) {
                        converted = convert_temperature(value, unit);
                        printf("Temperature record saved: %s %s (%.1f %s)\n", value_text, unit, converted, strcmp(unit, "C") == 0 ? "F" : "C");
                        printf("This is a record only. It is not a medical diagnosis.\n");
                    }
                }
                break;
            case 2:
                if (read_temperature(&value, unit) == 1) {
                    converted = convert_temperature(value, unit);
                    printf("%g %s = %.1f %s\n", value, unit, converted, strcmp(unit, "C") == 0 ? "F" : "C");
                }
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}

static void blood_pressure_record(int patient_id) {
    int systolic;
    int diastolic;
    int status;
    char systolic_text[20];
    char diastolic_text[20];

    printf("\n--- BLOOD PRESSURE RECORD ---\n");
    printf("Enter the readings from a blood pressure monitor.\n");
    status = read_whole("Enter systolic pressure in mmHg (60 to 260): ", &systolic);
    if (status == -1) {
        return;
    }
    if (status == 0 || systolic < 60 || systolic > 260) {
        printf("Invalid systolic pressure! Enter a whole number between 60 and 260.\n");
        return;
    }
    status = read_whole("Enter diastolic pressure in mmHg (30 to 160): ", &diastolic);
    if (status == -1) {
        return;
    }
    if (status == 0 || diastolic < 30 || diastolic > 160) {
        printf("Invalid diastolic pressure! Enter a whole number between 30 and 160.\n");
        return;
    }
    if (systolic <= diastolic) {
        printf("Invalid readings! The systolic pressure must be higher than the diastolic pressure.\n");
        return;
    }

    snprintf(systolic_text, sizeof(systolic_text), "%d", systolic);
    snprintf(diastolic_text, sizeof(diastolic_text), "%d", diastolic);
    if (save_health_record(patient_id, "BP", systolic_text, diastolic_text, "mmHg") == 1) {
        printf("Blood pressure record saved: %d/%d mmHg\n", systolic, diastolic);
        printf("This is a record only. It is not a medical diagnosis, and one reading cannot diagnose any condition.\n");
        printf("Please talk to a doctor about your readings.\n");
    }
}

static void view_health_history(int patient_id) {
    FILE *file = fopen("health_records.csv", "r");
    char line[200];
    struct HealthRecord r;
    double value;
    double converted;
    int temp_count = 0;
    int bp_count = 0;
    int skipped = 0;

    if (file == NULL) {
        printf("No health records found yet.\n");
        return;
    }

    printf("\n--- TEMPERATURE RECORDS ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n') {
            continue;
        }
        if (parse_health_line(line, &r) == 0) {
            skipped++;
            continue;
        }
        if (r.patient_id == patient_id && strcmp(r.type, "TEMP") == 0) {
            if (parse_number(r.value1, &value) == 1 && (strcmp(r.unit, "C") == 0 || strcmp(r.unit, "F") == 0)) {
                converted = convert_temperature(value, r.unit);
                printf("%s %s   %s %s (%.1f %s)\n", r.date, r.time, r.value1, r.unit, converted, strcmp(r.unit, "C") == 0 ? "F" : "C");
            } else {
                printf("%s %s   %s %s\n", r.date, r.time, r.value1, r.unit);
            }
            temp_count++;
        }
    }
    if (temp_count == 0) {
        printf("No temperature records.\n");
    }

    rewind(file);
    printf("\n--- BLOOD PRESSURE RECORDS ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n') {
            continue;
        }
        if (parse_health_line(line, &r) == 0) {
            continue;
        }
        if (r.patient_id == patient_id && strcmp(r.type, "BP") == 0) {
            printf("%s %s   %s/%s %s\n", r.date, r.time, r.value1, r.value2, r.unit);
            bp_count++;
        }
    }
    if (bp_count == 0) {
        printf("No blood pressure records.\n");
    }

    fclose(file);
    if (skipped > 0) {
        printf("\nNote: %d unreadable line(s) in health_records.csv were skipped.\n", skipped);
    }
}

void health_center(char email[50]) {
    int patient_id = get_patient_id(email);
    int choice;
    int status;

    if (patient_id == 0) {
        printf("Please create your profile first (option 7).\n");
        return;
    }

    clear_input();
    printf("\nThis section gives general health information only. It is not medical advice or a diagnosis.\n");
    do {
        printf("\n ..........PATIENT HEALTH & WELLNESS CENTER.......... \n");
        printf("1. BMI Calculator\n");
        printf("2. Heart Rate Calculator\n");
        printf("3. Temperature Record\n");
        printf("4. Blood Pressure Record\n");
        printf("5. View Health History\n");
        printf("0. Back to Patient Portal\n");
        status = read_whole("Select an option: ", &choice);
        if (status == -1) {
            return;
        }
        if (status == 0) {
            printf("Invalid choice. Please try again.\n");
            choice = -1;
            continue;
        }

        switch(choice) {
            case 1:
                bmi_calculator(patient_id);
                break;
            case 2:
                heart_rate_calculator();
                break;
            case 3:
                temperature_record(patient_id);
                break;
            case 4:
                blood_pressure_record(patient_id);
                break;
            case 5:
                view_health_history(patient_id);
                break;
            case 0:
                printf("Returning to Patient Portal\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}
