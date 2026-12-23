#include <stdio.h>
#include <string.h>
#include <ctype.h>
void trim(char input[], char output[]);
int main(){
    return 0;
}

void trim(char input[], char output[]){
    int start = 0, end = strlen(input), j;
    if (strlen(input)>0) end--;
    for(; isspace((unsigned char)input) && input[start]!='\0'; start++);
    for(; isspace((unsigned char)input) && input[end]!='\0', end--);
    
}
