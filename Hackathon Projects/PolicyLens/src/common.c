#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

void readLine(const char *prompt, char *buffer, int size)
{
    int ch;
    size_t length;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard extra input. */
        }
    }

    length = strlen(buffer);
    while (length > 0 && isspace((unsigned char)buffer[length - 1])) {
        buffer[--length] = '\0';
    }

    {
        size_t start = 0;
        while (buffer[start] != '\0' &&
               isspace((unsigned char)buffer[start])) {
            start++;
        }
        if (start > 0) {
            memmove(buffer, buffer + start, strlen(buffer + start) + 1);
        }
    }
}

int readInteger(const char *prompt, int minimum, int maximum)
{
    char input[100];
    char *end;
    long value;

    while (1) {
        readLine(prompt, input, sizeof(input));
        value = strtol(input, &end, 10);

        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (input[0] != '\0' && *end == '\0' &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }

        printf("Invalid input. Enter a whole number from %d to %d.\n",
               minimum, maximum);
    }
}

long readLongInteger(const char *prompt, long minimum, long maximum)
{
    char input[100];
    char *end;
    long value;

    while (1) {
        readLine(prompt, input, sizeof(input));
        value = strtol(input, &end, 10);

        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (input[0] != '\0' && *end == '\0' &&
            value >= minimum && value <= maximum) {
            return value;
        }

        printf("Invalid input. Enter a whole number from %ld to %ld.\n",
               minimum, maximum);
    }
}

float readFloatNumber(const char *prompt, float minimum, float maximum)
{
    char input[100];
    char *end;
    float value;

    while (1) {
        readLine(prompt, input, sizeof(input));
        value = strtof(input, &end);

        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (input[0] != '\0' && *end == '\0' &&
            value >= minimum && value <= maximum) {
            return value;
        }

        printf("Invalid input. Enter a number from %.1f to %.1f.\n",
               minimum, maximum);
    }
}

int readOptionalInteger(const char *prompt, int *value)
{
    char input[100];
    char *end;
    long parsed;

    while (1) {
        readLine(prompt, input, sizeof(input));
        if (input[0] == '\0') {
            return 0;
        }

        parsed = strtol(input, &end, 10);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (*end == '\0' && parsed >= 0 && parsed <= 120) {
            *value = (int)parsed;
            return 1;
        }

        printf("Enter a whole number from 0 to 120, or press Enter to leave blank.\n");
    }
}

int readOptionalLong(const char *prompt, long *value)
{
    char input[100];
    char *end;
    long parsed;

    while (1) {
        readLine(prompt, input, sizeof(input));
        if (input[0] == '\0') {
            return 0;
        }

        parsed = strtol(input, &end, 10);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (*end == '\0' && parsed >= 0) {
            *value = parsed;
            return 1;
        }

        printf("Enter a non-negative whole number, or press Enter to leave blank.\n");
    }
}

int readOptionalFloat(const char *prompt, float *value)
{
    char input[100];
    char *end;
    float parsed;

    while (1) {
        readLine(prompt, input, sizeof(input));
        if (input[0] == '\0') {
            return 0;
        }

        parsed = strtof(input, &end);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (*end == '\0' && parsed >= 0.0f && parsed <= 100.0f) {
            *value = parsed;
            return 1;
        }

        printf("Enter a score from 0 to 100, or press Enter to leave blank.\n");
    }
}

void waitForEnter(void)
{
    char line[8];
    printf("\nPress Enter to continue...");
    fgets(line, sizeof(line), stdin);
}
