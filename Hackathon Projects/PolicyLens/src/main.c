#include <stdio.h>
#include "common.h"
#include "applicant.h"
#include "policy.h"
#include "evaluation.h"
#include "reports.h"

static void showDashboard(const Applicant applicants[], int applicantCount,
                          const Policy policies[], int policyCount)
{
    int i, eligible = 0, notEligible = 0, incomplete = 0;

    printf("\n============================================================\n");
    printf("                    POLICYLENS DASHBOARD\n");
    printf("             Explainable Policy Evaluation System\n");
    printf("============================================================\n");
    printf("Registered applicants : %d\n", applicantCount);
    printf("Available policies    : %d\n", policyCount);

    if (policyCount > 0) {
        for (i = 0; i < applicantCount; i++) {
            Evaluation result = evaluateApplicant(&applicants[i], &policies[0]);
            if (result.status == 1)
                eligible++;
            else if (result.status == 0)
                notEligible++;
            else
                incomplete++;
        }

        printf("\nStatus summary for: %s\n", policies[0].name);
        printf("Eligible              : %d\n", eligible);
        printf("Not eligible          : %d\n", notEligible);
        printf("Incomplete            : %d\n", incomplete);
    }

    printf("============================================================\n");
}

static void evaluateOne(const Applicant applicants[], int applicantCount,
                        const Policy policies[], int policyCount)
{
    int id, applicantIndex, policyIndex;

    if (applicantCount == 0 || policyCount == 0) {
        printf("Add applicants and load policies before evaluation.\n");
        return;
    }

    listApplicants(applicants, applicantCount);
    id = readInteger("\nEnter applicant ID: ", 1, 999999);
    applicantIndex = findApplicantById(applicants, applicantCount, id);

    if (applicantIndex == -1) {
        printf("Applicant ID not found.\n");
        return;
    }

    listPolicies(policies, policyCount);
    policyIndex = readInteger("\nChoose policy number: ", 1, policyCount) - 1;

    {
        Evaluation result = evaluateApplicant(&applicants[applicantIndex],
                                              &policies[policyIndex]);
        displayEvaluation(&applicants[applicantIndex],
                          &policies[policyIndex], &result);
    }
}

static void evaluateAll(const Applicant applicants[], int applicantCount,
                        const Policy policies[], int policyCount)
{
    int i, policyIndex;

    if (applicantCount == 0 || policyCount == 0) {
        printf("No applicants or policies available.\n");
        return;
    }

    listPolicies(policies, policyCount);
    policyIndex = readInteger("\nChoose policy number: ", 1, policyCount) - 1;

    printf("\n--- BULK EVALUATION: %s ---\n", policies[policyIndex].name);
    for (i = 0; i < applicantCount; i++) {
        Evaluation result = evaluateApplicant(&applicants[i],
                                              &policies[policyIndex]);
        displayEvaluation(&applicants[i], &policies[policyIndex], &result);
    }
}

static void runWhatIf(const Applicant applicants[], int applicantCount,
                      const Policy policies[], int policyCount)
{
    int id, index, policyIndex;
    Applicant temporary;
    int value;
    long longValue;
    float floatValue;

    if (applicantCount == 0 || policyCount == 0) {
        printf("No applicants or policies available.\n");
        return;
    }

    listApplicants(applicants, applicantCount);
    id = readInteger("\nEnter applicant ID for what-if analysis: ", 1, 999999);
    index = findApplicantById(applicants, applicantCount, id);

    if (index == -1) {
        printf("Applicant ID not found.\n");
        return;
    }

    temporary = applicants[index];
    listPolicies(policies, policyCount);
    policyIndex = readInteger("\nChoose policy number: ", 1, policyCount) - 1;

    printf("\nEnter hypothetical values. Press Enter to keep the current value.\n");
    printf("Current age: ");
    if (temporary.hasAge) printf("%d\n", temporary.age);
    else printf("Missing\n");
    if (readOptionalInteger("Hypothetical age: ", &value)) {
        temporary.age = value;
        temporary.hasAge = 1;
    }

    printf("Current annual income: ");
    if (temporary.hasIncome) printf("%ld\n", temporary.income);
    else printf("Missing\n");
    if (readOptionalLong("Hypothetical annual income: ", &longValue)) {
        temporary.income = longValue;
        temporary.hasIncome = 1;
    }

    printf("Current academic score: ");
    if (temporary.hasScore) printf("%.2f\n", temporary.score);
    else printf("Missing\n");
    if (readOptionalFloat("Hypothetical score: ", &floatValue)) {
        temporary.score = floatValue;
        temporary.hasScore = 1;
    }

    printf("\nThis is a temporary simulation. The saved applicant record is unchanged.\n");
    {
        Evaluation result = evaluateApplicant(&temporary, &policies[policyIndex]);
        displayEvaluation(&temporary, &policies[policyIndex], &result);
    }
}

int main(void)
{
    Applicant applicants[MAX_APPLICANTS];
    Policy policies[MAX_POLICIES];
    int applicantCount = loadApplicants(applicants, MAX_APPLICANTS);
    int policyCount = loadPolicies(policies, MAX_POLICIES);
    int choice;

    do {
        printf("\n\n");
        printf("============================================================\n");
        printf("                         POLICYLENS\n");
        printf("              Policy Evaluation & Decision Support\n");
        printf("============================================================\n");
        printf("1. Dashboard\n");
        printf("2. Add applicant\n");
        printf("3. View applicants\n");
        printf("4. Edit applicant\n");
        printf("5. View available policies\n");
        printf("6. Evaluate one applicant\n");
        printf("7. Evaluate all applicants\n");
        printf("8. What-if analysis\n");
        printf("9. Generate evaluation report\n");
        printf("10. View saved reports\n");
        printf("0. Exit\n");
        printf("------------------------------------------------------------\n");

        choice = readInteger("Select an option: ", 0, 10);

        switch (choice) {
            case 1:
                showDashboard(applicants, applicantCount, policies, policyCount);
                break;
            case 2:
                addApplicant(applicants, &applicantCount);
                break;
            case 3:
                listApplicants(applicants, applicantCount);
                break;
            case 4:
                editApplicant(applicants, applicantCount);
                break;
            case 5:
                listPolicies(policies, policyCount);
                break;
            case 6:
                evaluateOne(applicants, applicantCount, policies, policyCount);
                break;
            case 7:
                evaluateAll(applicants, applicantCount, policies, policyCount);
                break;
            case 8:
                runWhatIf(applicants, applicantCount, policies, policyCount);
                break;
            case 9:
                generateApplicantReport(applicants, applicantCount,
                                        policies, policyCount);
                break;
            case 10:
                viewSavedReports();
                break;
            case 0:
                printf("PolicyLens closed. Thank you.\n");
                break;
            default:
                printf("Invalid menu option.\n");
        }

        if (choice != 0)
            waitForEnter();

    } while (choice != 0);

    return 0;
}
