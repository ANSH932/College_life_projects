#include <stdio.h>
#include <string.h>
#include "applicant.h"

#define APPLICANT_FILE "data/applicants.txt"

int loadApplicants(Applicant applicants[], int capacity)
{
    FILE *file = fopen(APPLICANT_FILE, "r");
    char line[300];
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (count < capacity && fgets(line, sizeof(line), file) != NULL) {
        Applicant a;
        int fields = sscanf(line, "%d|%79[^|]|%d|%ld|%f|%d|%d|%d",
                            &a.id, a.name, &a.age, &a.income, &a.score,
                            &a.hasAge, &a.hasIncome, &a.hasScore);

        if (fields == 8) {
            applicants[count++] = a;
        }
    }

    fclose(file);
    return count;
}

int saveApplicants(const Applicant applicants[], int count)
{
    FILE *file = fopen(APPLICANT_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Could not open %s for writing.\n", APPLICANT_FILE);
        return 0;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%d|%ld|%.2f|%d|%d|%d\n",
                applicants[i].id, applicants[i].name,
                applicants[i].age, applicants[i].income,
                applicants[i].score, applicants[i].hasAge,
                applicants[i].hasIncome, applicants[i].hasScore);
    }

    fclose(file);
    return 1;
}

int findApplicantById(const Applicant applicants[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (applicants[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addApplicant(Applicant applicants[], int *count)
{
    Applicant a;
    char prompt[120];

    if (*count >= MAX_APPLICANTS) {
        printf("Applicant storage is full.\n");
        return;
    }

    printf("\n--- ADD APPLICANT ---\n");
    a.id = readInteger("Enter applicant ID: ", 1, 999999);

    if (findApplicantById(applicants, *count, a.id) != -1) {
        printf("That ID already exists. Use a unique ID.\n");
        return;
    }

    readLine("Enter applicant name: ", a.name, sizeof(a.name));
    if (a.name[0] == '\0' || strchr(a.name, '|') != NULL) {
        printf("Name cannot be blank or contain the | character.\n");
        return;
    }

    a.age = 0;
    a.income = 0;
    a.score = 0.0f;

    snprintf(prompt, sizeof(prompt),
             "Age (0-120, press Enter if unknown): ");
    a.hasAge = readOptionalInteger(prompt, &a.age);

    snprintf(prompt, sizeof(prompt),
             "Annual family income in rupees (Enter if unknown): ");
    a.hasIncome = readOptionalLong(prompt, &a.income);

    snprintf(prompt, sizeof(prompt),
             "Academic score percentage (0-100, Enter if unknown): ");
    a.hasScore = readOptionalFloat(prompt, &a.score);

    applicants[*count] = a;
    (*count)++;

    if (saveApplicants(applicants, *count)) {
        printf("Applicant added and saved successfully.\n");
    }
}

void listApplicants(const Applicant applicants[], int count)
{
    int i;

    printf("\n--- APPLICANT RECORDS ---\n");
    if (count == 0) {
        printf("No applicant records found.\n");
        return;
    }

    printf("%-7s %-22s %-8s %-14s %-10s\n",
           "ID", "NAME", "AGE", "INCOME (Rs.)", "SCORE");
    printf("-----------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-7d %-22.22s ", applicants[i].id, applicants[i].name);

        if (applicants[i].hasAge)
            printf("%-8d ", applicants[i].age);
        else
            printf("%-8s ", "Missing");

        if (applicants[i].hasIncome)
            printf("%-14ld ", applicants[i].income);
        else
            printf("%-14s ", "Missing");

        if (applicants[i].hasScore)
            printf("%-10.2f\n", applicants[i].score);
        else
            printf("%-10s\n", "Missing");
    }
}

void editApplicant(Applicant applicants[], int count)
{
    int id, index, value;
    long longValue;
    float floatValue;
    char prompt[120];
    char newName[NAME_LENGTH];

    printf("\n--- EDIT APPLICANT ---\n");
    id = readInteger("Enter applicant ID to edit: ", 1, 999999);
    index = findApplicantById(applicants, count, id);

    if (index == -1) {
        printf("Applicant ID not found.\n");
        return;
    }

    printf("Leave a field blank to keep its current value.\n");

    readLine("New name (blank = unchanged): ", newName, sizeof(newName));
    if (newName[0] != '\0' && strchr(newName, '|') == NULL) {
        strcpy(applicants[index].name, newName);
    }

    if (applicants[index].hasAge)
        printf("Current age: %d\n", applicants[index].age);
    else
        printf("Current age: Missing\n");
    snprintf(prompt, sizeof(prompt), "New age (0-120, blank = unchanged): ");
    if (readOptionalInteger(prompt, &value)) {
        applicants[index].age = value;
        applicants[index].hasAge = 1;
    }

    if (applicants[index].hasIncome)
        printf("Current income: %ld\n", applicants[index].income);
    else
        printf("Current income: Missing\n");
    snprintf(prompt, sizeof(prompt), "New annual income (blank = unchanged): ");
    if (readOptionalLong(prompt, &longValue)) {
        applicants[index].income = longValue;
        applicants[index].hasIncome = 1;
    }

    if (applicants[index].hasScore)
        printf("Current score: %.2f\n", applicants[index].score);
    else
        printf("Current score: Missing\n");
    snprintf(prompt, sizeof(prompt), "New score 0-100 (blank = unchanged): ");
    if (readOptionalFloat(prompt, &floatValue)) {
        applicants[index].score = floatValue;
        applicants[index].hasScore = 1;
    }

    if (saveApplicants(applicants, count))
        printf("Applicant record updated.\n");
}
