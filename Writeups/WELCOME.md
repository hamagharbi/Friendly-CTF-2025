# WELCOME Writeup
**Description:**
Welcome to the world of reverse engineering!
**Attachment:**
[WELCOME](../Welcome/main)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=8a7729ff70ee76040baa7db7ac156e3586c05132, for GNU/Linux 3.2.0, not stripped

It's a linux executable.

All we have to do is to type `strings`

    strings main | grep Securinets{

And it will output the flag.

    Securinets{Th3_R3v3rs3_4dv3ntur3_B3g1ns_H3r3}

***Author: OTC***