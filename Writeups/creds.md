# IDA Writeup
**Description:**
Come on — these creds are easy to enter.

**Attachment:**
[creds](../creds/main)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=4d7fdf19a8bf76af935fa8a1e3544d4e0441ab82, for GNU/Linux 3.2.0, not stripped

It's a linux executable.

We use `IDA` to decompile the program:

![creds](../Screenshots/creds.png)

After decompiling the program we notice that:

- The program asks for a username and a password.
- Both are reversed and encoded in base64 and compared by those strings consecutively `=MENYBXbhMHdmt0c3knch5WakJ3b` and `/gTN2EyTyljRDFFb`.

So we can use `Cyberchef` to decode those strings and after decoding them we find:

- **username :** ordinary7sKfts!mpX4C
- **password :** lQCF9rO!658?

So the flag will be:

    Securinets{ordinary7sKfts!mpX4C_lQCF9rO!658?}

***Author: OTC***