#include <stdio.h>
#include <string.h>
#include "evaluation.h"

Evaluation evaluateApplicant(const Applicant *a, const Policy *p)
{
    Evaluation result;
    int failed = 0;
    int missing = 0;

    memset(&result, 0, sizeof(result));

    if (!a->hasAge) {
        result.ageCheck = -1;
        strcpy(result.ageReason, "Age information is missing.");
        missing = 1;
    } else if (a->age < p->minimumAge) {
        result.ageCheck = 0;
        snprintf(result.ageReason, sizeof(result.ageReason),
                 "Age %d is below the minimum of %d.",
                 a->age, p->minimumAge);
        failed = 1;
    } else {
        result.ageCheck = 1;
        snprintf(result.ageReason, sizeof(result.ageReason),
                 "Age %d meets the minimum of %d.",
                 a->age, p->minimumAge);
    }

    if (!a->hasIncome) {
        result.incomeCheck = -1;
        strcpy(result.incomeReason, "Annual family income is missing.");
        missing = 1;
    } else if (a->income >= p->maximumIncome) {
        result.incomeCheck = 0;
        snprintf(result.incomeReason, sizeof(result.incomeReason),
                 "Income Rs. %ld is not below Rs. %ld.",
                 a->income, p->maximumIncome);
        failed = 1;
    } else {
        result.incomeCheck = 1;
        snprintf(result.incomeReason, sizeof(result.incomeReason),
                 "Income Rs. %ld is below Rs. %ld.",
                 a->income, p->maximumIncome);
    }

    if (!a->hasScore) {
        result.scoreCheck = -1;
        strcpy(result.scoreReason, "Academic score information is missing.");
        missing = 1;
    } else if (a->score < p->minimumScore) {
        result.scoreCheck = 0;
        snprintf(result.scoreReason, sizeof(result.scoreReason),
                 "Score %.2f%% is below the required %.2f%%.",
                 a->score, p->minimumScore);
        failed = 1;
    } else {
        result.scoreCheck = 1;
        snprintf(result.scoreReason, sizeof(result.scoreReason),
                 "Score %.2f%% meets the required %.2f%%.",
                 a->score, p->minimumScore);
    }

    if (failed)
        result.status = 0;
    else if (missing)
        result.status = -1;
    else
        result.status = 1;

    if (a->hasAge && (a->age < 0 || a->age > 100)) {
        strcpy(result.warning[result.warningCount++],
               "Age is outside the expected review range (0-100).");
    }
    if (a->hasIncome && a->income < 0) {
        strcpy(result.warning[result.warningCount++],
               "Income cannot be negative.");
    }
    if (a->hasScore && (a->score < 0.0f || a->score > 100.0f)) {
        strcpy(result.warning[result.warningCount++],
               "Academic score must be between 0 and 100.");
    }

    return result;
}

static const char *checkLabel(int check)
{
    if (check == 1) return "PASS";
    if (check == 0) return "FAIL";
    return "MISSING";
}

void displayEvaluation(const Applicant *a,
                       const Policy *p,
                       const Evaluation *r)
{
    int i;

    printf("\n============================================================\n");
    printf("POLICY EVALUATION RESULT\n");
    printf("============================================================\n");
    printf("Applicant : %s (ID: %d)\n", a->name, a->id);
    printf("Policy    : %s\n", p->name);
    printf("------------------------------------------------------------\n");
    printf("[%-7s] Age      - %s\n", checkLabel(r->ageCheck), r->ageReason);
    printf("[%-7s] Income   - %s\n", checkLabel(r->incomeCheck), r->incomeReason);
    printf("[%-7s] Score    - %s\n", checkLabel(r->scoreCheck), r->scoreReason);
    printf("------------------------------------------------------------\n");

    if (r->status == 1)
        printf("FINAL STATUS: ELIGIBLE\n");
    else if (r->status == 0)
        printf("FINAL STATUS: NOT ELIGIBLE\n");
    else
        printf("FINAL STATUS: INCOMPLETE - MORE INFORMATION REQUIRED\n");

    if (r->warningCount > 0) {
        printf("\nDATA REVIEW WARNINGS:\n");
        for (i = 0; i < r->warningCount; i++)
            printf("- %s\n", r->warning[i]);
    }

    printf("============================================================\n");
}
