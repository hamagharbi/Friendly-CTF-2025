#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

static inline unsigned char rol8(unsigned char x, int r){
    r &= 7;
    return (unsigned char)(((x << r) | (x >> (8 - r))) & 0xFF);
}
static inline unsigned char ror8(unsigned char x, int r){
    r &= 7;
    return (unsigned char)(((x >> r) | (x << (8 - r))) & 0xFF);
}

int main(int argc, char **argv){
    if (argc != 2){
        fprintf(stderr, "Usage: %s <plaintext>\n", argv[0]);
        return 1;
    }

    const unsigned char *in = (const unsigned char*)argv[1];
    size_t n = strlen((const char*)in);

    uint32_t seed32 = (uint32_t)time(NULL);
    srand(seed32);

    unsigned char *buf = (unsigned char*)malloc(n + n);
    if(!buf){ perror("malloc"); return 1; }

    for(size_t i=0; i<n; i++){
        unsigned char b = in[i];
        unsigned char k1 = (unsigned char)(rand() & 0xFF);
        b = (unsigned char)((b + k1) & 0xFF);

        unsigned char k2 = (unsigned char)(rand() & 0xFF);
        b ^= k2;

        if (i % 2 == 1) b = rol8(b, 5);   
        else            b = ror8(b, 6);   

        buf[i] = b;
    }

    for(size_t i=0; i<n/2; i++){
        unsigned char t = buf[i];
        buf[i] = buf[n-1-i];
        buf[n-1-i] = t;
    }

    for(size_t i=0; i<n; i++){
        buf[n + i] = (unsigned char)(i + 1);
    }

    FILE *f = fopen("output.enc","wb");
    if(!f){ perror("fopen"); free(buf); return 1; }

    unsigned char seed6[6] = {
        (unsigned char)( seed32        & 0xFF),
        (unsigned char)((seed32 >> 8 ) & 0xFF),
        (unsigned char)((seed32 >> 16) & 0xFF),
        (unsigned char)((seed32 >> 24) & 0xFF),
        0x00, 0x00
    };
    if (fwrite(seed6,1,6,f) != 6) { perror("fwrite seed"); fclose(f); free(buf); return 1; }
    if (fwrite(buf,1,n+n,f) != n+n) { perror("fwrite body"); fclose(f); free(buf); return 1; }

    fclose(f);
    free(buf);
    printf("Encrypted data written to output.enc\n");
    return 0;
}