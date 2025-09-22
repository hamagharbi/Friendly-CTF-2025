#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char encrypted_flag[36] = {0x3A, 0x0C, 0x0A, 0x1C, 0x1B, 0x00, 0x07, 0x0C, 0x1D, 0x1A, 0x12, 0x31, 0x59, 0x1B, 0x36, 0x2A, 0x58, 0x19, 0x01, 0x5A, 0x1B, 0x36, 0x3B, 0x5A, 0x04, 0x5A, 0x04, 0x0B, 0x5A, 0x1B, 0x36, 0x3D, 0x01, 0x5D, 0x1D, 0x14};

int check_flag(char* str) {
	if (strlen(str) != 36) {
		return 0;
	}
	int key = 0x69;
	for (int i = 0; i < strlen(str); i++) {
		if (((unsigned char)str[i] ^ key) != encrypted_flag[i]) {
			return 0;
		}
	}
	return 1;
}

int main() {

	char input[100];
	printf("Give me the flag : ");
	fgets(input, sizeof(input), stdin);
	input[strcspn(input, "\n")] = 0;
	if (check_flag(input)) {
		puts("Correct flag!");
	}
	else {
		puts("Wrong flag!");
	}
	return 0;
}
