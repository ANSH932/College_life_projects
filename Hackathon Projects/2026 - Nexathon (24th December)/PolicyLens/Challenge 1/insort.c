#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "insort.h"
void trim(char input[], char output[]){
    int start = 0, end = strlen(input);
    if (strlen(input)>0) end--;
    for(; input[start]!='\0' && isspace((unsigned char)input[end]); start++);
    for(; input[end]!='\0' && isspace((unsigned char)input[end]); end--);
    if (input[end]=='\0') end--;
    if (input[end]=='\n') end--;
    for(; start<=end; start++){
        static int i = 0;
        input[start] = output[i];
        i++;
    }
}