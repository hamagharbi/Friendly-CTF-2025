#include <stdio.h>
#include <string.h>
#include <openssl/md5.h>

int main() {
    const char *prefix = "Securinets{";
    const char *suffix = "}";
    const char *target_hash = "12e3b8baeb54f07b1d944e64fbcfb1c8";

    char candidate[32];
    strcpy(candidate, prefix);
    int prefix_len = strlen(prefix);
    candidate[prefix_len + 10] = '}';   
    candidate[prefix_len + 11] = '\0';

    unsigned char digest[MD5_DIGEST_LENGTH];
    char md5string[MD5_DIGEST_LENGTH*2 + 1];

    for (long long i = 0; i < 10000000000LL; i++) {
        long long n = i;
        for (int pos = 9; pos >= 0; pos--) {
            candidate[prefix_len + pos] = '0' + (n % 10);
            n /= 10;
        }

        MD5((unsigned char*)candidate, prefix_len + 11, digest);

        for (int j = 0; j < MD5_DIGEST_LENGTH; j++) {
            sprintf(&md5string[j*2], "%02x", digest[j]);
        }

        if (strcmp(md5string, target_hash) == 0) {
            printf("FOUND : %s\n", candidate);
            return 0;
        }

        if (i % 100000000 == 0) { 
            printf("Checked %lldM...\n", i/1000000);
        }
    }

    printf("Not found.\n");
    return 1;
}
