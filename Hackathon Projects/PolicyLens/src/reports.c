#include <stdio.h>
#include <time.h>
#include "reports.h"
#include "evaluation.h"
#include "applicant.h"

#define REPORT_FILE "reports/evaluation_reports.txt"

static void writeOneEvaluation(FILE *file, const Applicant *a,
                               const Policy *p, const Evaluation *r)
{
    int i;

    fprintf(file, "\nApplicant: %s (ID: %d)\n", a->name, a->id);
    fprintf(file, "Policy: %s\n", p->name);
    fprintf(file, "Age: %s - %s\n",
            r->ageCheck == 1 ? "PASS" :
            r->ageCheck == 0 ? "FAIL" : "MISSING", r->ageReason);
    fprintf(file, "Income: %s - %s\n",
            r->incomeCheck == 1 ? "PASS" :
            r->incomeCheck == 0 ? "FAIL" : "MISSING", r->incomeReason);
    fprintf(file, "Score: %s - %s\n",
            r->scoreCheck == 1 ? "PASS" :
            r->scoreCheck == 0 ? "FAIL" : "MISSING", r->scoreReason);

    if (r->status == 1)
        fprintf(file, "FINAL STATUS: ELIGIBLE\n");
    else if (r->status == 0)
        fprintf(file, "FINAL STATUS: NOT ELIGIBLE\n");
    else
        fprintf(file, "FINAL STATUS: INCOMPLETE\n");

    for (i = 0; i < r->warningCount; i++)
        fprintf(file, "WARNING: %s\n", r->warning[i]);

    fprintf(file, "------------------------------------------------------------\n");
}

void generateApplicantReport(const Applicant applicants[], int applicantCount,
                             const Policy policies[], int policyCount)
{
    int id, index, i;
    char timestamp[40];
    time_t now = time(NULL);
    struct tm *localTime = localtime(&now);
    FILE *file;

    if (applicantCount == 0 || policyCount == 0) {
        printf("Applicants or policies are not available.\n");
        return;
    }

    listApplicants(applicants, applicantCount);
    id = readInteger("\nEnter applicant ID for the report: ", 1, 999999);
    index = findApplicantById(applicants, applicantCount, id);

    if (index == -1) {
        printf("Applicant ID not found.\n");
        return;
    }

    file = fopen(REPORT_FILE, "a");
    if (file == NULL) {
        printf("Could not open report file. Check the reports folder.\n");
        return;
    }

    if (localTime != NULL)
        strftime(timestamp, sizeof(timestamp), "%d-%m-%Y %H:%M:%S", localTime);
    else
        snprintf(timestamp, sizeof(timestamp), "Time unavailable");

    fprintf(file, "\n============================================================\n");
    fprintf(file, "POLICYLENS EVALUATION REPORT\nGenerated: %s\n", timestamp);
    fprintf(file, "============================================================\n");

    for (i = 0; i < policyCount; i++) {
        Evaluation result = evaluateApplicant(&applicants[index], &policies[i]);
        writeOneEvaluation(file, &applicants[index], &policies[i], &result);
    }

    fclose(file);
    printf("Report saved to %s\n", REPORT_FILE);
}

void viewSavedReports(void)
{
    FILE *file = fopen(REPORT_FILE, "r");
    char line[300];

    if (file == NULL) {
        printf("No saved reports yet. Generate a report first.\n");
        return;
    }

    printf("\n--- SAVED EVALUATION REPORTS ---\n\n");
    while (fgets(line, sizeof(line), file) != NULL)
        fputs(line, stdout);

    fclose(file);
}
