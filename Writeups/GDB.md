# GDB Writeup
**Description :**
gdb gdb gdb gdb gdb gdb gdb!!

**Attachment :**
[GDB](../GDB/main)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=3533b88faee70e4181406192224b6d7bd80e0747, for GNU/Linux 3.2.0, not stripped

It's a linux executable.

Given that the challenge is literally named "GDB" and the description emphasizes it repeatedly, this is a clear hint that we should use **GDB (GNU Debugger)** to solve this challenge.

## Dynamic Analysis with GDB

Let's load the program in GDB and analyze it:

```bash
$ gdb main
```

First, we examine all available functions to understand the program structure:

```bash
pwndbg> info functions
All defined functions:

Non-debugging symbols:
0x0000000000001000  _init
0x0000000000001070  __cxa_finalize@plt
0x0000000000001080  puts@plt
0x0000000000001090  strlen@plt
0x00000000000010a0  __stack_chk_fail@plt
0x00000000000010b0  __printf_chk@plt
0x00000000000010c0  main
0x00000000000010e0  _start
0x0000000000001110  deregister_tm_clones
0x0000000000001140  register_tm_clones
0x0000000000001180  __do_global_dtors_aux
0x00000000000011c0  frame_dummy
0x00000000000011d0  a
0x0000000000001370  b
0x0000000000001c10  c
0x0000000000001d00  d
0x0000000000001e00  decrypt
0x00000000000028d4  _fini
```

We can see several interesting functions: `a`, `b`, `c`, `d`, and most importantly, `decrypt`. This suggests the flag might be hidden in the `decrypt` function.

Let's set a breakpoint at main and run the program:

```bash
pwndbg> break main
Breakpoint 1 at 0x10c0
pwndbg> run
```

When we examine the disassembly at the breakpoint:

```asm
► 0x5555555550c0 <main>        endbr64
  0x5555555550c4 <main+4>      sub    rsp, 8
  0x5555555550c8 <main+8>      lea    rdi, [rip + 0x1f3f]     RDI => 0x55555555700e ◂— 'Use GDB to get the flag!'
  0x5555555550cf <main+15>     call   puts@plt
  0x5555555550d4 <main+20>     xor    eax, eax
  0x5555555550d6 <main+22>     add    rsp, 8
  0x5555555550da <main+26>     ret
```

The program simply prints "Use GDB to get the flag!" and exits. This confirms we need to use GDB to access the hidden functionality.

## Using GDB's Jump Command

Since we identified a `decrypt` function that's never called by main, we can use GDB's `jump` command to redirect program execution to that function:

```bash
pwndbg> jump decrypt
Continuing at 0x555555555e00.
Flag: Securinets{I_h0p3_y0u_und3rst4nd_Th3_r0l3_0f_GDB!!}
[Inferior 1 (process 3901) exited normally]
```

The flag was hidden in a function that the program never calls naturally, demonstrating the power of dynamic analysis with GDB to bypass intended program flow.

    Securinets{I_h0p3_y0u_und3rst4nd_Th3_r0l3_0f_GDB!!}

***Author: OTC***