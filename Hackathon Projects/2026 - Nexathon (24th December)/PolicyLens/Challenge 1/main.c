#include <stdio.h>
#include <stdlib.h>
#include "insort.h"
typedef struct main
{
    int age, income, ID;
    char name[50]; 
    float score;
}Applicant;

int main(){
    Applicant applicant;
    char user1[5], user2[5];
    do{
        system("cls");
        printf("--- POLICYLENS DAHSBOARD ---\n1: Register a new applicant\n2: Display all applicants\n3: Search applicants using their IDs\n4: Update applicant information\n5: Delete applicant records\n6: Exit\n\nEnter the value: ");
        fgets(user1, sizeof(user1), stdin);
        trim(user1[5], user2[5]);
        printf("%s", user2);

    }while(user2!="6");

    return 0;
}