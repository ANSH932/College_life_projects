#ifndef COMMON_H
#define COMMON_H

#define MAX_APPLICANTS 200
#define MAX_POLICIES 20
#define NAME_LENGTH 80
#define REASON_LENGTH 160

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    long income;
    float score;
    int hasAge;
    int hasIncome;
    int hasScore;
} Applicant;

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int minimumAge;
    long maximumIncome;
    float minimumScore;
} Policy;

typedef struct {
    int status; /* 1 = eligible, 0 = not eligible, -1 = incomplete */
    int ageCheck;
    int incomeCheck;
    int scoreCheck;
    char ageReason[REASON_LENGTH];
    char incomeReason[REASON_LENGTH];
    char scoreReason[REASON_LENGTH];
    int warningCount;
    char warning[3][REASON_LENGTH];
} Evaluation;

void readLine(const char *prompt, char *buffer, int size);
int readInteger(const char *prompt, int minimum, int maximum);
long readLongInteger(const char *prompt, long minimum, long maximum);
float readFloatNumber(const char *prompt, float minimum, float maximum);
int readOptionalInteger(const char *prompt, int *value);
int readOptionalLong(const char *prompt, long *value);
int readOptionalFloat(const char *prompt, float *value);
void waitForEnter(void);

#endif
