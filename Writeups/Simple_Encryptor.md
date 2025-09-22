# Simple_Encryptor Writeup
**Description:**
Input: text. Output: gibberish in a file.

**Attachment:**
[main](../Simple_Encryptor/main),
[ouptut](../Simple_Encryptor/output.enc)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=5cfbf29a7229e31dab2c03a19d326a6da6cce2e5, for GNU/Linux 3.2.0, stripped

It's a linux executable.

We use `IDA` to decompile the program. 

```c
__int64 __fastcall main(int a1, char **a2, char **a3)
{
  char v4; // [rsp+10h] [rbp-50h]
  char v5; // [rsp+10h] [rbp-50h]
  unsigned __int8 v6; // [rsp+10h] [rbp-50h]
  char v7; // [rsp+10h] [rbp-50h]
  char v8; // [rsp+11h] [rbp-4Fh]
  unsigned int seed; // [rsp+14h] [rbp-4Ch]
  size_t i; // [rsp+18h] [rbp-48h]
  size_t j; // [rsp+20h] [rbp-40h]
  unsigned __int64 k; // [rsp+28h] [rbp-38h]
  char *s; // [rsp+30h] [rbp-30h]
  size_t v14; // [rsp+38h] [rbp-28h]
  _BYTE *ptr; // [rsp+40h] [rbp-20h]
  FILE *stream; // [rsp+48h] [rbp-18h]
  unsigned int v17; // [rsp+52h] [rbp-Eh] BYREF
  char v18; // [rsp+56h] [rbp-Ah]
  char v19; // [rsp+57h] [rbp-9h]
  unsigned __int64 v20; // [rsp+58h] [rbp-8h]

  v20 = __readfsqword(0x28u);
  if ( a1 == 2 )
  {
    s = a2[1];
    v14 = strlen(s);
    seed = time(0);
    srand(seed);
    ptr = malloc(2 * v14);
    if ( ptr )
    {
      for ( i = 0; i < v14; ++i )
      {
        v4 = s[i];
        v5 = rand() + v4;
        v6 = rand() ^ v5;
        if ( (i & 1) != 0 )
          v7 = sub_12C9(v6, 5);
        else
          v7 = sub_12FE(v6, 6);
        ptr[i] = v7;
      }
      for ( j = 0; j < v14 >> 1; ++j )
      {
        v8 = ptr[j];
        ptr[j] = ptr[v14 - j - 1];
        ptr[v14 - j - 1] = v8;
      }
      for ( k = 0; k < v14; ++k )
        ptr[k + v14] = k + 1;
      stream = fopen("output.enc", "wb");
      if ( stream )
      {
        v17 = seed;
        v18 = 0;
        v19 = 0;
        if ( fwrite(&v17, 1u, 6u, stream) == 6 )
        {
          if ( fwrite(ptr, 1u, 2 * v14, stream) == 2 * v14 )
          {
            fclose(stream);
            free(ptr);
            puts("Encrypted data written to output.enc");
            return 0;
          }
          else
          {
            perror("fwrite body");
            fclose(stream);
            free(ptr);
            return 1;
          }
        }
        else
        {
          perror("fwrite seed");
          fclose(stream);
          free(ptr);
          return 1;
        }
      }
      else
      {
        perror("fopen");
        free(ptr);
        return 1;
      }
    }
    else
    {
      perror("malloc");
      return 1;
    }
  }
  else
  {
    fprintf(stderr, "Usage: %s <plaintext>\n", *a2);
    return 1;
  }
}
```

The program implements a custom encryption algorithm with the following steps:

### 1. Input Validation and Setup
- Takes a single command-line argument (the plaintext to encrypt)
- Uses `time(0)` as a random seed for reproducibility
- Allocates a buffer of size `2 * input_length`

### 2. Character Transformation (First Loop)
For each character in the input string:
```c
v4 = s[i];                    // Original character
v5 = rand() + v4;            // Add random number to character
v6 = rand() ^ v5;            // XOR with another random number
```

Then applies position-dependent operations:
- **Odd positions (i & 1 != 0)**: Calls `sub_12C9(v6, 5)` which is **ROL8** (rotate left 5 bits) 
- **Even positions**: Calls `sub_12FE(v6, 6)` which is **ROR8** (rotate right 6 bits)


### 3. String Reversal (Second Loop)
```c
for ( j = 0; j < v14 >> 1; ++j )
{
  v8 = ptr[j];
  ptr[j] = ptr[v14 - j - 1];
  ptr[v14 - j - 1] = v8;
}
```
This reverses the entire encrypted string.

### 4. Padding Addition (Third Loop)
```c
for ( k = 0; k < v14; ++k )
  ptr[k + v14] = k + 1;
```
Appends sequential numbers (1, 2, 3, ..., length) to the end of the encrypted data.

### 5. File Output
The program writes to `output.enc`:
- **Header (6 bytes)**: The random seed (4 bytes) + 2 null bytes
- **Body**: The encrypted data (2 * input_length bytes)

Now we can write our solver:

```c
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

    uint32_t seed32 = (uint32_t)buf[0]
                    | ((uint32_t)buf[1] << 8)
                    | ((uint32_t)buf[2] << 16)
                    | ((uint32_t)buf[3] << 24);
    srand(seed32);

    size_t clen = (size_t)fsize - 6;
    if (clen == 0 || (clen & 1)){
        fprintf(stderr, "Padding/length mismatch: need even bytes after seed.\n");
        free(buf);
        return 1;
    }
    size_t n = clen / 2;
    unsigned char *ciph = buf + 6;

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

    unsigned char *work = (unsigned char*)malloc(n);
    if(!work){ perror("malloc"); free(buf); return 1; }
    memcpy(work, ciph, n);

    for (size_t i=0; i<n/2; i++){
        unsigned char t = work[i];
        work[i] = work[n-1-i];
        work[n-1-i] = t;
    }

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

    unsigned char *pt = (unsigned char*)malloc(n);
    if(!pt){ perror("malloc"); free(k2s); free(k1s); free(work); free(buf); return 1; }

    for (size_t i=0; i<n; i++){
        unsigned char b = work[i];

        if (i % 2 == 1) b = ror8(b, 5);  
        else            b = rol8(b, 6);  

        b ^= k2s[i];
        b = (unsigned char)((b - k1s[i]) & 0xFF);

        pt[i] = b;
    }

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
```

Running our solver, it will output the flag:

    Securinets{S0m3_R0t4t1on5_X0r_S33d_Stuff}

***Author: OTC***