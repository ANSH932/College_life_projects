#ifndef EVALUATION_H
#define EVALUATION_H

#include "common.h"

Evaluation evaluateApplicant(const Applicant *applicant, const Policy *policy);
void displayEvaluation(const Applicant *applicant,
                       const Policy *policy,
                       const Evaluation *result);

#endif
