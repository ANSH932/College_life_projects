#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main()
{
	char num[3], a, b;
	printf("Enter a Hexdecimal number of 2 characters: ");
	scanf("%s", num);
	a = num[0];
	b = num[1];
	if (strlen(num)==2 && ((a>='A' && a<='F') || (a>='0' && a<='9') || (a>='a' && a<='f')) && ((b>='A' && b<='F') || (b>='0' && b<='9') || (b>='a' && b<='f'))){
		if (a>='0' && a<='9') a = a - '0';
		else if (a>='a' && a<='f') a = a - 'a' + 10;
		else if (a>='A' && a<='F') a = a - 'A' +10;
		
		if (b>='0' && b<='9') b = b - '0';
		else if (b>='a' && b<='f') b = b - 'a' + 10;
		else if (b>='A' && b<='F') b = b - 'A' +10;

		printf("Answer = %d\n", a*16+b);
	}
	else if (strlen(num)>2) printf("Only 2 digits are allowed\n");
	else printf("This is not a Hexadecimal Number\n");
	return 0;
}
