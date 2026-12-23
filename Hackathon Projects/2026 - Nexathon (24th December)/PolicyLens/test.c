#include <stdio.h>
int main(){
    for (int i = 0; i<=5; i++){
        static int j = 0;
        printf("%d\n", j);
        j++;
    }
    return 0;
}