// decrypt.c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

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
        fprintf(stderr, "Usage: %s <cipher_file>\n", argv[0]);
        return 1;
    }

    // Read file
    FILE *f = fopen(argv[1],"rb");
    if(!f){ perror("fopen"); return 1; }
    if (fseek(f, 0, SEEK_END) != 0) { perror("fseek"); fclose(f); return 1; }
    long fsize = ftell(f);
    if (fsize < 6) { fprintf(stderr, "File too small.\n"); fclose(f); return 1; }
    rewind(f);

    unsigned char *buf = (unsigned char*)malloc((size_t)fsize);
    if(!buf){ perror("malloc"); fclose(f); return 1; }
    if (fread(buf,1,(size_t)fsize,f) != (size_t)fsize){ perror("fread"); free(buf); fclose(f); return 1; }
    fclose(f);

    // Seed (first 6 bytes; srand uses low 4, LE)
    uint32_t seed32 = (uint32_t)buf[0]
                    | ((uint32_t)buf[1] << 8)
                    | ((uint32_t)buf[2] << 16)
                    | ((uint32_t)buf[3] << 24);
    srand(seed32);

    // Split cipher/pad
    size_t clen = (size_t)fsize - 6;
    if (clen == 0 || (clen & 1)){
        fprintf(stderr, "Padding/length mismatch: need even bytes after seed.\n");
        free(buf);
        return 1;
    }
    size_t n = clen / 2;
    unsigned char *ciph = buf + 6;

    // Validate padding = 01..n
    for (size_t i=0; i<n; i++){
        unsigned char expect = (unsigned char)(i + 1);
        unsigned char have   = ciph[n + i];
        if (have != expect){
            fprintf(stderr, "Bad padding at +%zu: have %02x, expected %02x\n",
                    i, (unsigned)have, (unsigned)expect);
            free(buf);
            return 1;
        }
    }

    // First n bytes are reversed, rotated/xor/added bytes
    unsigned char *work = (unsigned char*)malloc(n);
    if(!work){ perror("malloc"); free(buf); return 1; }
    memcpy(work, ciph, n);

    // Reverse back to original order
    for (size_t i=0; i<n/2; i++){
        unsigned char t = work[i];
        work[i] = work[n-1-i];
        work[n-1-i] = t;
    }

    // Regenerate k1,k2 in the SAME order as encryption (per byte)
    unsigned char *k1s = (unsigned char*)malloc(n);
    unsigned char *k2s = (unsigned char*)malloc(n);
    if(!k1s || !k2s){
        perror("malloc");
        free(k2s); free(k1s); free(work); free(buf);
        return 1;
    }
    for (size_t i=0; i<n; i++){
        k1s[i] = (unsigned char)(rand() & 0xFF);
        k2s[i] = (unsigned char)(rand() & 0xFF);
    }

    // Invert per byte:
    //   if i odd -> inverse of rol5 is ror5
    //   if i even -> inverse of ror6 is rol6
    //   then undo XOR, then undo add
    unsigned char *pt = (unsigned char*)malloc(n);
    if(!pt){ perror("malloc"); free(k2s); free(k1s); free(work); free(buf); return 1; }

    for (size_t i=0; i<n; i++){
        unsigned char b = work[i];

        if (i % 2 == 1) b = ror8(b, 5);  // inverse of rol5
        else            b = rol8(b, 6);  // inverse of ror6

        b ^= k2s[i];
        b = (unsigned char)((b - k1s[i]) & 0xFF);

        pt[i] = b;
    }

    // Output plaintext to stdout and decrypted.bin
    fwrite(pt, 1, n, stdout);

    FILE *fo = fopen("decrypted.bin", "wb");
    if (fo){
        fwrite(pt, 1, n, fo);
        fclose(fo);
    } else {
        perror("fopen decrypted.bin");
    }

    free(pt); free(k2s); free(k1s); free(work); free(buf);
    return 0;
}
