# Packer Writeup
**Description:**
Like a suitcase: everything’s inside, nothing wants to come out.

**Attachment:**
[Packer](../Packer/task)

We start by running the command `file` to know the type of our file:

    task: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), statically linked, no section header

We notice that our file is a linux executable.

The name of the challenge is interesting, right?!
In fact this program is packed by `UPX`.

To proove that we type:

    upx -t task

And it will output:

    testing task [OK]

    Tested 1 file.

`UPX` is a free, secure, portable, extendable, high-performance executable packer for several executable formats.

You can download `UPX` using the command:
    
    sudo apt install upx

We can unpack this program by typing:

    upx -d task

And now we use `IDA` to decompile the program.

```c
__int64 __fastcall main(int a1, char **a2, char **a3)
{
  int v4; // [rsp+4h] [rbp-3Ch] BYREF
  size_t v5; // [rsp+8h] [rbp-38h]
  char *v6; // [rsp+10h] [rbp-30h]
  void *ptr; // [rsp+18h] [rbp-28h]
  char s[24]; // [rsp+20h] [rbp-20h] BYREF
  unsigned __int64 v9; // [rsp+38h] [rbp-8h]

  v9 = __readfsqword(0x28u);
  printf("Enter the key: ");
  if ( fgets(s, 17, stdin) )
  {
    v5 = strlen(s);
    if ( v5 && s[v5 - 1] == 10 )
      s[--v5] = 0;
    if ( v5 == 16 )
    {
      v6 = s;
      if ( (unsigned int)sub_1329(s) )
      {
        ptr = malloc(0x30u);
        if ( ptr )
        {
          v4 = 0;
          if ( (unsigned int)sub_15DA(v6, &unk_2020, 48, ptr, &v4) )
          {
            fwrite(ptr, 1u, v4, stdout);
            fputc(10, stdout);
            free(ptr);
            return 0;
          }
          else
          {
            fwrite("Decrypt failed.\n", 1u, 0x10u, stderr);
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
        fwrite("Wrong key.\n", 1u, 0xBu, stderr);
        return 1;
      }
    }
    else
    {
      fwrite("Key must be exactly 16 characters.\n", 1u, 0x23u, stderr);
      return 1;
    }
  }
  else
  {
    fwrite("Error reading key.\n", 1u, 0x13u, stderr);
    return 1;
  }
}
```

Based on the decompilation we notice that the program asks for a key that has a length of 16.

The key is passed to `sub_1329` function to check if it is correct or not.

We see now the decompilation of `sub_1329` function:

```c
_BOOL8 __fastcall sub_1329(__int64 a1)
{
  int i; // [rsp+18h] [rbp-68h]
  int j; // [rsp+1Ch] [rbp-64h]
  int k; // [rsp+20h] [rbp-60h]
  int v5; // [rsp+24h] [rbp-5Ch]
  int m; // [rsp+28h] [rbp-58h]
  int v7; // [rsp+30h] [rbp-50h]
  int v8; // [rsp+34h] [rbp-4Ch]
  int v9; // [rsp+38h] [rbp-48h]
  int v10; // [rsp+3Ch] [rbp-44h]
  int v11; // [rsp+40h] [rbp-40h]
  int v12; // [rsp+44h] [rbp-3Ch]
  int v13; // [rsp+48h] [rbp-38h]
  int v14; // [rsp+4Ch] [rbp-34h]
  int v15; // [rsp+50h] [rbp-30h]
  int v16; // [rsp+54h] [rbp-2Ch]
  int v17; // [rsp+58h] [rbp-28h]
  int v18; // [rsp+5Ch] [rbp-24h]
  int v19; // [rsp+60h] [rbp-20h]
  int v20; // [rsp+64h] [rbp-1Ch]
  int v21; // [rsp+68h] [rbp-18h]
  int v22; // [rsp+6Ch] [rbp-14h]
  unsigned __int64 v23; // [rsp+78h] [rbp-8h]

  v23 = __readfsqword(0x28u);
  for ( i = 0; i <= 15; ++i )
    *(&v7 + i) = *(unsigned __int8 *)(i + a1);
  for ( j = 0; j <= 15; ++j )
  {
    if ( *(&v7 + j) <= 31 || *(&v7 + j) > 126 )
      return 0;
  }
  if ( v7 + v8 != 165 )
    return 0;
  if ( v7 - v8 != 5 )
    return 0;
  if ( v9 + v10 != 183 )
    return 0;
  if ( v9 - v10 != -7 )
    return 0;
  for ( k = 4; k <= 7; ++k )
  {
    if ( *(&v7 + k) <= 47 || *(&v7 + k) > 57 )
      return 0;
  }
  if ( v13 + v12 + v11 + v14 != 201 )
    return 0;
  if ( v11 + 2 * v12 + 3 * v13 + 4 * v14 != 508 )
    return 0;
  if ( 1000 * (v11 - 48) + 100 * (v12 - 48) + 10 * (v13 - 48) + v14 - 48 != 2025 )
    return 0;
  if ( v15 != 95 )
    return 0;
  if ( v18 != 95 )
    return 0;
  if ( v16 + v17 != 141 )
    return 0;
  if ( v16 - v17 != 39 )
    return 0;
  if ( v19 + v20 != 158 )
    return 0;
  if ( v19 - v20 != 52 )
    return 0;
  if ( v21 + v22 != 66 )
    return 0;
  if ( v21 != v22 )
    return 0;
  v5 = 0;
  for ( m = 0; m <= 15; ++m )
    v5 += *(&v7 + m);
  return (unsigned __int8)v5 == 80;
}
```

The `sub_1329` function serves as a key validator that checks if the 16-character input key meets specific mathematical constraints. It first copies each byte of the input into local variables (v7-v22), ensures all characters are printable ASCII (32-126), then applies various mathematical relationships between character positions: pairs of characters must satisfy specific addition/subtraction equations (e.g., positions 0-1 must sum to 165 and differ by 5), positions 4-7 must be digits that form the number 2025, certain positions must be underscores, and finally the sum of all 16 ASCII values must equal 1360 (checked as sum % 256 = 80). This creates a constraint satisfaction problem that determines the valid 16-character decryption key.

We can now write our python solver to find the key:

```py
from z3 import *

k = [Int(f'k{i}') for i in range(16)]
s = Solver()

for i in range(16):
    s.add(And(k[i] >= 0x20, k[i] <= 0x7E))

s.add(k[0] + k[1] == 165)   
s.add(k[0] - k[1] == 5)     
s.add(k[2] + k[3] == 183)   
s.add(k[2] - k[3] == -7)    

for i in range(4, 8):
    s.add(And(k[i] >= ord('0'), k[i] <= ord('9')))

s.add(k[4] + k[5] + k[6] + k[7] == 201)                 
s.add(1*k[4] + 2*k[5] + 3*k[6] + 4*k[7] == 508)

num_4 = (k[4]-ord('0'))*1000 + (k[5]-ord('0'))*100 + (k[6]-ord('0'))*10 + (k[7]-ord('0'))
s.add(num_4 == 2025)

s.add(k[8]  == 95)
s.add(k[11] == 95)

s.add(k[9] + k[10] == 141)  
s.add(k[9] - k[10] == 39)   

s.add(k[12] + k[13] == 158) 
s.add(k[12] - k[13] == 52)  

s.add(k[14] + k[15] == 66)  
s.add(k[14] == k[15])

sum_all = Sum(k)
t = Int('t')
s.add(sum_all == 256*t + 0x50)

if s.check() != sat:
    print("UNSAT")
else:
    m = s.model()
    key_bytes = bytes(m[x].as_long() for x in k)
    print("Key :", key_bytes.decode('ascii'))
```

Running our solver will give us the key:

    UPX_2025_Z3_i5!!

But hold on this is not the real flag in fact this key is used for `AES-ECB` as we see in `sub_15DA` function:

```c
__int64 __fastcall sub_15DA(__int64 a1, __int64 a2, unsigned int a3, __int64 a4, _DWORD *a5)
{
  __int64 v6; // rax
  int v10; // [rsp+38h] [rbp-18h] BYREF
  int v11; // [rsp+3Ch] [rbp-14h]
  __int64 v12; // [rsp+40h] [rbp-10h]
  unsigned __int64 v13; // [rsp+48h] [rbp-8h]

  v13 = __readfsqword(0x28u);
  v10 = 0;
  v11 = 0;
  v12 = EVP_CIPHER_CTX_new();
  if ( !v12 )
    return 0;
  v6 = EVP_aes_128_ecb();
  if ( (unsigned int)EVP_DecryptInit_ex(v12, v6, 0, a1, 0) == 1
    && (EVP_CIPHER_CTX_set_padding(v12, 1), (unsigned int)EVP_DecryptUpdate(v12, a4, &v10, a2, a3) == 1)
    && (v11 = v10, (unsigned int)EVP_DecryptFinal_ex(v12, v10 + a4, &v10) == 1) )
  {
    v11 += v10;
    *a5 = v11;
    EVP_CIPHER_CTX_free(v12);
    return 1;
  }
  else
  {
    EVP_CIPHER_CTX_free(v12);
    return 0;
  }
}
```

Once the correct 16-character key is found, it's used as the AES-128 key in the `sub_15DA` function, which performs AES-ECB decryption on encrypted data stored at `&unk_2020`. The function uses OpenSSL's EVP library to decrypt 48 bytes of ciphertext using the validated key, and if successful, outputs the decrypted plaintext which contains the actual flag. This two-stage process ensures that only someone who can solve the mathematical constraints can obtain the proper decryption key to reveal the hidden flag.

We can now run the program and give it the correct key:

    Enter the key: UPX_2025_Z3_i5!!
    Securinets{UPX_4nd_AES_4_Cr4zy_C0mb0s!}

And it will output the flag:

    Securinets{UPX_4nd_AES_4_Cr4zy_C0mb0s!}

***Author: OTC***