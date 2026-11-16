#include <stdio.h>
#include <unistd.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
int main(){
	int count;
	char PIN[13], *e1="Pass", *e2="Pass", *e3="Pass", *e4="Pass", *e5="Pass", *e6="Pass", *e7="Pass", *e8="Pass", *status = "REJECTED";
	printf("Enter the Identity Number: ");
	scanf(" %c", &PIN);

	if (PIN[1]=='1') count = 1;
	if 

	if (strlen(PIN==12)){
		if (PIN[0]>='1' && PIN[0]<='9' && PIN[1]>='0' && PIN[1]<='9' && PIN[2]>='0' && PIN[2]<='9' && PIN[3]>='0' && PIN[3]<='9' && PIN[4]>='0' && PIN[4]<='9' && PIN[5]>='0' && PIN[5]<='9' && PIN[6]>='0' && PIN[7]<='9' && PIN[8]>='0' && PIN[8]<='9' && PIN[9]>='0' && PIN[9]<='9' && PIN[10]>='0' && PIN[10]<='9' && PIN[11]>='0' && PIN[11]<='9' && ((PIN[12]=='\n' && PIN[13]=='\0') || PIN[12]=='\0')){

			if ((PIN[0]+PIN[1]+PIN[2]+PIN[3]+PIN[4]+PIN[5]+PIN[6]+PIN[7]+PIN[8]+PIN[9]+PIN[10]+PIN[11])%3==0){

				if ((PIN[0])){}

			}

			else
				e4 = "Reject: E04\n";
		}

		else
			e1 = "Reject: E01\n";
	}

	else 
		e2 = "Reject: E02\n";
	printf("Status = %s\nInput Format Validator Result: ", status);
}
