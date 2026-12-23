#include <stdio.h>
int main(){
    FILE *file = fopen("users.csv", "w");
    if (file == NULL){
        printf("Unable to open the file\n");
        return 1;
    }

    fprintf(file, "Name,Age,Income,Score\n");

    fprintf(file, "Ansh,18,200000,57.40\n");
    fprintf(file, "Jaideep,17,250000,72.00\n");
    fprintf(file, "Prasandeep,20,250000,72.00\n");
    fclose(file);

    char name[30];
    int age, income;
    float score;
    fopen("users.csv", "r");

    fscanf(file, "%*[^\n]");
    printf("%-20s %-8s %-12s %-10s\n", "NAME", "AGE", "INCOME", "SCORE");

    printf("--------------------------------------------------------\n");

    while(fscanf(file, "%29[^,],%d,%d,%f", name, &age, &income, &score) == 4){
        printf("%-20s %-8d %-12d %-10.2f", name, age, income, score);
    }
    fclose(file);
    printf("\nData Saved Successfully\n");
    return 0;
}