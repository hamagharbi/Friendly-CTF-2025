# strings Writeup
**Description:**
Whenever you get stuck, just pull the strings — they might spill the secrets.
**Attachment:**
[strings](../Strings/main)

## Solution

We start by running the command `file` to know the type of our file:
    
    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=a521f31cd02512fc81b67f80fc4a9e6c68c81ae2, for GNU/Linux 3.2.0, not stripped

It's a linux executable.

The same method as the `Welcome` task we type `strings` but we should add an argument `-e l` since the flag is encoded in utf-16 little endian.

    strings -e l main | grep Securinets{

And it will output the flag:

    Securinets{No_Strings_No_Life}

***Author: OTC***