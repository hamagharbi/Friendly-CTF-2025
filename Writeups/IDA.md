# IDA Writeup
**Description:**
IDA: your all-in-one toolbox for disassembling, debugging, and understanding binaries.

**Attachment:**
[IDA](../IDA/main)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=b0c5afb0504f5bb96d4d0e21ac1baffa34c5927c, for GNU/Linux 3.2.0, stripped

It's a linux executable.

The name of the task is `IDA` so we have to use it to find our flag.

After decompiling the program with IDA we got:

![IDA](../Screenshots/IDA.png)

First the program asks for an input which is the flag, then it is check with a function called `sub_11E9` if it returns 1 then the flag is correct otherwise it is wrong.

After the decompiling this function we got this:

![IDA1](../Screenshots/IDA1.png)

- First it checks if the flag length is 36.
- Second it checks if each byte from the flag xored by `0x69` is equal to each byte from an array called `byte_4020`.

We can find the values of this array.

![IDA2](../Screenshots/IDA2.png)

Knowing the values of this array we can now write our solver:

```py
enc_flag = [0x3A, 0x0C, 0x0A, 0x1C, 0x1B, 0x00, 0x07, 0x0C, 0x1D, 0x1A, 0x12, 0x31, 0x59, 0x1B, 0x36, 0x2A, 0x58, 0x19, 0x01, 0x5A, 0x1B, 0x36, 0x3B, 0x5A, 0x04, 0x5A, 0x04, 0x0B, 0x5A, 0x1B, 0x36, 0x3D, 0x01, 0x5D, 0x1D, 0x14]

for i in range(len(enc_flag)):
    enc_flag[i] ^= 0x69

flag = ''.join(chr(x) for x in enc_flag)
print(flag)
```

Running our solver it will output the flag:

    Securinets{X0r_C1ph3r_R3m3mb3r_Th4t}

***Author: OTC***