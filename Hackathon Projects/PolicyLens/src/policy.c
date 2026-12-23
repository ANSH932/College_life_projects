#include <stdio.h>
#include "policy.h"

#define POLICY_FILE "data/policies.txt"

int loadPolicies(Policy policies[], int capacity)
{
    FILE *file = fopen(POLICY_FILE, "r");
    char line[250];
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (count < capacity && fgets(line, sizeof(line), file) != NULL) {
        Policy p;
        if (sscanf(line, "%d|%79[^|]|%d|%ld|%f",
                   &p.id, p.name, &p.minimumAge,
                   &p.maximumIncome, &p.minimumScore) == 5) {
            policies[count++] = p;
        }
    }

    fclose(file);
    return count;
}

void listPolicies(const Policy policies[], int count)
{
    int i;

    printf("\n--- AVAILABLE POLICIES ---\n");
    if (count == 0) {
        printf("No policy definitions found in data/policies.txt.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\n%d. %s (Policy ID: %d)\n",
               i + 1, policies[i].name, policies[i].id);
        printf("   Minimum age       : %d years\n", policies[i].minimumAge);
        printf("   Maximum income    : below Rs. %ld per year\n",
               policies[i].maximumIncome);
        printf("   Minimum score     : %.1f%%\n", policies[i].minimumScore);
    }
}
