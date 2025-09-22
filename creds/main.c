#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encode_base64(const char *input, char *output) {
    static const char base64_chars[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789+/";
    size_t len = strlen(input);
    size_t i = 0, j = 0;

    while (i < len) {
        unsigned char a3[3] = {0, 0, 0};
        size_t chunk = 0;
        for (; chunk < 3 && i < len; ++chunk, ++i) {
            a3[chunk] = (unsigned char)input[i];
        }

        unsigned char a4[4];
        a4[0] = (a3[0] & 0xfc) >> 2;
        a4[1] = ((a3[0] & 0x03) << 4) | ((a3[1] & 0xf0) >> 4);
        a4[2] = ((a3[1] & 0x0f) << 2) | ((a3[2] & 0xc0) >> 6);
        a4[3] = a3[2] & 0x3f;

        for (size_t k = 0; k < 4; ++k) {
            if (k >= chunk + 1) {
                output[j++] = '=';
            } else {
                output[j++] = base64_chars[a4[k]];
            }
        }
    }
    output[j] = '\0';
}

void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

int main() {
    char username[100];
    printf("Enter the username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;
    char output[200];
    encode_base64(username, output);
    reverse_string(output);
    if (strcmp(output, "=MENYBXbhMHdmt0c3knch5WakJ3b") == 0) {
        printf("Correct Username!\n");
    } else {
        printf("Access Denied\n");
        exit(0);
    }
    char password[100];
    printf("Enter the password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    char encoded[200];
    encode_base64(password, encoded);
    reverse_string(encoded);
    if (strcmp(encoded, "/gTN2EyTyljRDFFb") == 0) {
        printf("Correct Password!\n");
    } else {
        printf("Access Denied\n");
        exit(0);
    }
    printf("Here is your reward: Securinets{%s_%s}\n", username, password);
    return 0;
}