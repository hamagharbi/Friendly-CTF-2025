#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

unsigned char t[] = {
  0x78,0x78,0x69,0x6c,0x7a,0x79,0x77,0x12,0x65,0x26,0x69,0x30,0x66,0x79,0x15,0x2c,
  0x79,0x31,0x6c,0x18,0x65,0x6b,0x2d,0x67,0x7a,0x6b,0x21,0x31,0x79,0x31,0x25,0x19,
  0x7b,0x75,0x2d,0x33,0x65,0x6f,0x76,0x0f,0x65,0x26,0x65,0x67,0x77,0x78,0x33,0x1b,
  0x79,0x32,0x76,0x18,0x63,0x75,0x2d,0x67,0x2c,0x26,0x19,0x67,0x74,0x6c,0x77,0x28,
  0x28,0x74,0x25,0x38
};

const char *tbl = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

const char *key = "GDB";

size_t t_len = sizeof(t);

size_t a(const unsigned char *in, size_t len, unsigned char *out, unsigned char key) {
    for (size_t i = 0; i < len; i++) out[i] = in[i] ^ key;
    return len;
}

size_t b(const unsigned char *in, size_t len, unsigned char *out) {
    for (size_t i = 0; i < len; i++) {
        unsigned char c = in[i];
        if (c >= 33 && c <= 126)
            out[i] = 33 + ((c - 33 + 47) % 94);
        else
            out[i] = c;
    }
    return len;
}

size_t c(const unsigned char *in, size_t in_len, unsigned char *out) {
    int rev[256]; memset(rev, -1, sizeof(rev));
    
    for (int i = 0; tbl[i]; i++) rev[(unsigned char)tbl[i]] = i;

    size_t out_index = 0, i;
    int buffer = 0, bits = 0;

    for (i = 0; i < in_len; i++) {
        unsigned char c = in[i];
        if (c == '=') break;
        int val = rev[c];
        if (val < 0) continue;
        buffer = (buffer << 6) | val;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out[out_index++] = (buffer >> bits) & 0xFF;
        }
    }
    return out_index;
}

void d(const char *cipher, char *plain) {
    int n = strlen(cipher);
    int keylen = strlen(key);
    for (int i = 0, j = 0; i < n; i++) {
        char c = cipher[i];
        if (c >= 'A' && c <= 'Z') {
            plain[i] = ((c - 'A') - (key[j % keylen] - 'A') + 26) % 26 + 'A';
            j++;
        } else if (c >= 'a' && c <= 'z') {
            plain[i] = ((c - 'a') - (key[j % keylen] - 'A') + 26) % 26 + 'a';
            j++;
        } else {
            plain[i] = c;  
        }
    }
    plain[n] = '\0';
}


void decrypt() {
    unsigned char step1[256], step2[256], step3[256];
    char step4[256];

    size_t len1 = a(t, t_len, step1, 0x50);
    size_t len2 = b(step1, len1, step2);
    size_t len3 = c(step2, len2, step3);

    step3[len3] = '\0';  
    d((char*)step3, step4);

    printf("Flag: %s\n", step4);
}


int main() {
    printf("Use GDB to get the flag!\n");
    return 0;
}