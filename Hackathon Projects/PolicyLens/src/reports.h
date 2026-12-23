#ifndef REPORTS_H
#define REPORTS_H

#include "common.h"

void generateApplicantReport(const Applicant applicants[], int applicantCount,
                             const Policy policies[], int policyCount);
void viewSavedReports(void);

#endif
