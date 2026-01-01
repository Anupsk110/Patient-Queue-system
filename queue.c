#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FILE_NAME "queue.txt"

struct Patient {
    char name[50];
    int age;
    char disease[50];
    char priority[10];
};

int getPriorityValue(char priority[]) {
    if (strcmp(priority, "Critical") == 0)
        return 3;
    else if (strcmp(priority, "Serious") == 0)
        return 2;
    else
        return 1;
}

void addPatient(char name[], int age, char disease[], char priority[]) {
    struct Patient patients[100], newPatient;
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp != NULL) {
        while (fscanf(fp, "%49[^|]|%d|%49[^|]|%9[^\n]\n",
                      patients[count].name,
                      &patients[count].age,
                      patients[count].disease,
                      patients[count].priority) != EOF) {
            count++;
        }
        fclose(fp);
    }

    strcpy(newPatient.name, name);
    newPatient.age = age;
    strcpy(newPatient.disease, disease);
    strcpy(newPatient.priority, priority);

    int i = count - 1;
    while (i >= 0 &&
           getPriorityValue(patients[i].priority) <
           getPriorityValue(newPatient.priority)) {
        patients[i + 1] = patients[i];
        i--;
    }
    patients[i + 1] = newPatient;
    count++;

    fp = fopen(FILE_NAME, "w");
    for (int j = 0; j < count; j++) {
        fprintf(fp, "%s|%d|%s|%s\n",
                patients[j].name,
                patients[j].age,
                patients[j].disease,
                patients[j].priority);
    }
    fclose(fp);

    printf("Patient added successfully\n");
}

void admitPatient() {
    struct Patient patients[100];
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("No patients in queue\n");
        return;
    }

    while (fscanf(fp, "%49[^|]|%d|%49[^|]|%9[^\n]\n",
                  patients[count].name,
                  &patients[count].age,
                  patients[count].disease,
                  patients[count].priority) != EOF) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("No patients in queue\n");
        return;
    }

    struct Patient p = patients[0];

    fp = fopen(FILE_NAME, "w");
    for (int i = 1; i < count; i++) {
        fprintf(fp, "%s|%d|%s|%s\n",
                patients[i].name,
                patients[i].age,
                patients[i].disease,
                patients[i].priority);
    }
    fclose(fp);

    printf("Admitted Patient:\n");
    printf("Name: %s\nAge: %d\nDisease: %s\nPriority: %s\n",
           p.name, p.age, p.disease, p.priority);
}

// Display waiting list
void displayQueue() {
    struct Patient p;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No patients waiting\n");
        return;
    }

    int i = 1;
    printf("Waiting List:\n");
    while (fscanf(fp, "%49[^|]|%d|%49[^|]|%9[^\n]\n",
                  p.name, &p.age, p.disease, p.priority) != EOF) {
        printf("%d. %s | %s | %s\n",
               i++, p.name, p.disease, p.priority);
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        if (strcmp(argv[1], "add") == 0) {
            addPatient(argv[2], atoi(argv[3]), argv[4], argv[5]);
        }
        else if (strcmp(argv[1], "admit") == 0) {
            admitPatient();
        }
        else if (strcmp(argv[1], "display") == 0) {
            displayQueue();
        }
    }
    return 0;
}
