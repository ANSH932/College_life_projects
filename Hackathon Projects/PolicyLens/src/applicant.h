#ifndef APPLICANT_H
#define APPLICANT_H

#include "common.h"

int loadApplicants(Applicant applicants[], int capacity);
int saveApplicants(const Applicant applicants[], int count);
void addApplicant(Applicant applicants[], int *count);
void listApplicants(const Applicant applicants[], int count);
void editApplicant(Applicant applicants[], int count);
int findApplicantById(const Applicant applicants[], int count, int id);

#endif
