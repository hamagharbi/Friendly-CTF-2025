#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
	char* flag = "Securinets{Th3_R3v3rs3_4dv3ntur3_B3g1ns_H3r3}";
	char input[64];
	printf("Welcome to our friendly CTF\n");
	printf("Enter the flag: ");
	fgets(input, sizeof(input), stdin);
	if (strncmp(input, flag, strlen(flag)) == 0) {
		printf("Correct!\n");
	} else {
		printf("Incorrect, try again.\n");
	}
	return 0;
}
