#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/evp.h>

static const unsigned char CIPHERTEXT[] = {
    0x3b, 0xb0, 0x23, 0x0c, 0xf8, 0xbb, 0xca, 0x9c, 0xbd, 0x2d, 0x4b, 0x8b, 0x6f, 0x39, 0x38, 0x6c, 0x21, 0x3a, 0xdd, 0x31, 0xf1, 0x99, 0xa6, 0x30, 0x6f, 0x05, 0x90, 0x62, 0x24, 0xe0, 0xc2, 0x1d, 0x56, 0xc0, 0xb8, 0xe0, 0xa1, 0xe7, 0x6e, 0xf7, 0xde, 0xfa, 0x24, 0x06, 0x99, 0x08, 0xed, 0x1b
};
static const size_t CIPHERTEXT_LEN = sizeof(CIPHERTEXT);

static int key_ok(const unsigned char k_[16]) {
    int k[16];
    for (int i = 0; i < 16; i++) k[i] = (int)k_[i];

    for (int i = 0; i < 16; i++) {
        if (k[i] < 0x20 || k[i] > 0x7E) return 0;
    }

    if (k[0] + k[1] != 165) return 0;       
    if (k[0] - k[1] != 5) return 0;         
    if (k[2] + k[3] != 183) return 0;       
    if (k[2] - k[3] != -7) return 0;        

    for (int i = 4; i <= 7; i++) {
        if (k[i] < '0' || k[i] > '9') return 0;
    }
    if (k[4] + k[5] + k[6] + k[7] != 201) return 0;        
    if (1*k[4] + 2*k[5] + 3*k[6] + 4*k[7] != 508) return 0;
    int num = (k[4]-'0')*1000 + (k[5]-'0')*100 + (k[6]-'0')*10 + (k[7]-'0');
    if (num != 2025) return 0;

    if (k[8] != 95) return 0;
    if (k[11] != 95) return 0;

    if (k[9] + k[10] != 141) return 0;      
    if (k[9] - k[10] != 39) return 0;       

    if (k[12] + k[13] != 158) return 0;     
    if (k[12] - k[13] != 52) return 0;      

    if (k[14] + k[15] != 66) return 0;      
    if (k[14] != k[15]) return 0;

    int sum = 0;
    for (int i = 0; i < 16; i++) sum += k[i];
    if ((sum & 0xFF) != 0x50) return 0;     

    return 1;
}


static int aes128_ecb_decrypt(const unsigned char *key,
                              const unsigned char *in, int inlen,
                              unsigned char *out, int *outlen)
{
    int len=0, total=0;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return 0;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_128_ecb(), NULL, key, NULL) != 1) goto err;
    EVP_CIPHER_CTX_set_padding(ctx, 1); 

    if (EVP_DecryptUpdate(ctx, out, &len, in, inlen) != 1) goto err;
    total = len;

    if (EVP_DecryptFinal_ex(ctx, out + total, &len) != 1) goto err;
    total += len;

    *outlen = total;
    EVP_CIPHER_CTX_free(ctx);
    return 1;
err:
    EVP_CIPHER_CTX_free(ctx);
    return 0;
}

int main(void) {
    unsigned char keybuf[17]; 

    printf("Enter the key: ");
    if (!fgets((char*)keybuf, sizeof(keybuf), stdin)) {
        fprintf(stderr, "Error reading key.\n");
        return 1;
    }

    size_t L = strlen((char*)keybuf);
    if (L && keybuf[L-1] == '\n') { keybuf[--L] = '\0'; }

    if (L != 16) {
        fprintf(stderr, "Key must be exactly 16 characters.\n");
        return 1;
    }

    const unsigned char *key = keybuf;
    if (!key_ok(key)) {
        fprintf(stderr, "Wrong key.\n");
        return 1;
    }

    if (CIPHERTEXT_LEN == 0 || (CIPHERTEXT_LEN % 16) != 0) {
        fprintf(stderr, "Ciphertext missing or invalid length.\n");
        return 1;
    }

    unsigned char *plain = (unsigned char*)malloc(CIPHERTEXT_LEN);
    if (!plain) { perror("malloc"); return 1; }

    int outlen = 0;
    if (!aes128_ecb_decrypt(key, CIPHERTEXT, (int)CIPHERTEXT_LEN, plain, &outlen)) {
        fprintf(stderr, "Decrypt failed.\n");
        free(plain);
        return 1;
    }

    fwrite(plain, 1, outlen, stdout);
    fputc('\n', stdout);
    free(plain);
    return 0;
}