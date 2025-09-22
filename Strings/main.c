#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
	char* flag = "S\0e\0c\0u\0r\0i\0n\0e\0t\0s\0{\0N\0o\0_\0S\0t\0r\0i\0n\0g\0s\0_\0N\0o\0_\0L\0i\0f\0e\0}\0";
	char input[100];
	printf("Enter the flag : ");
	fgets(input, 100, stdin);
	for (int i = 0 ; i < strlen(input) - 1 ; i++) {
		if (input[i] != flag[i * 2]) {
			printf("Incorrect flag!\n");
			return 1;
		}
	}
	printf("Correct flag!\n");
	return 0;
}
