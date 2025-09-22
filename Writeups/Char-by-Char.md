# Char-by-Char Writeup
**Description :**
Prove your worth — one character at a time.

nc 20.42.80.181 1337

**Attachment:**
[main](../Brute%20Force/main)

## Solution

We start by running the command `file` to know the type of our file:

```
main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=1220d02d6e26640e84a8cfa4b888c0e0a2b66ffd, for GNU/Linux 3.2.0, stripped
```

It's a linux executable.

We use `IDA` to decompile our program.

```c
__int64 __fastcall main(__int64 a1, char **a2, char **a3)
{
  int v4; // [rsp+0h] [rbp-B0h]
  int v5; // [rsp+4h] [rbp-ACh]
  size_t i; // [rsp+8h] [rbp-A8h]
  FILE *stream; // [rsp+10h] [rbp-A0h]
  size_t v8; // [rsp+18h] [rbp-98h]
  char s[136]; // [rsp+20h] [rbp-90h] BYREF
  unsigned __int64 v10; // [rsp+A8h] [rbp-8h]

  v10 = __readfsqword(0x28u);
  sub_12A9(a1, a2, a3);
  stream = fopen("flag.txt", "r");
  if ( stream )
  {
    if ( fgets(s, 128, stream) )
    {
      fclose(stream);
      s[strcspn(s, "\r\n")] = 0;
      v8 = strlen(s);
      for ( i = 0; i < v8; ++i )
      {
        printf("> ");
        fflush(stdout);
        v4 = getchar();
        if ( v4 == 13 )
          v4 = getchar();
        if ( v4 == 10 )
          goto LABEL_9;
        do
          v5 = getchar();
        while ( v5 != 10 && v5 != -1 );
        if ( (_BYTE)v4 != s[i] )
        {
LABEL_9:
          puts("Incorrect :(");
          return 1;
        }
        puts("Correct!");
      }
      return 0;
    }
    else
    {
      perror("read flag");
      fclose(stream);
      return 1;
    }
  }
  else
  {
    perror("flag.txt");
    return 1;
  }
}
```

The program implements a character-by-character flag guessing challenge where it reads the actual flag from a file called "flag.txt" on the remote server, then prompts the user to input each character of the flag one at a time. For each character position, it displays a ">" prompt, reads a single character from the user, and immediately compares it against the corresponding character in the stored flag - if the character matches, it prints "Correct!" and moves to the next position, but if it doesn't match (or if the user presses Enter without input), it prints "Incorrect :(" and terminates the program

Now we write our solver and test it in the remote:
```py
from pwn import *
import string
import time

context.log_level = "error"

def solve_char_by_char():
    charset = "Securinets{}" + string.ascii_letters + string.digits + "_"
    flag = ""
    
    while True:
        found = False
        for c in charset:
            try:
                p = remote("20.42.80.181", 1337)
                
                for known_char in flag:
                    p.recvuntil(b"> ")
                    p.sendline(known_char.encode())
                    response = p.recvline(timeout=0.05)
                    if b"Incorrect" in response:
                        p.close()
                        break
                
                p.recvuntil(b"> ")
                p.sendline(c.encode())
                response = p.recvline(timeout=2)
                
                if b"Correct!" in response:
                    flag += c
                    print(f"Found: {flag}")
                    found = True
                    p.close()
                    if c == '}':
                        print(f"Final flag: {flag}")
                        return flag
                    break
                    
                p.close()
                time.sleep(0.1)
                
            except:
                continue
                
        if not found:
            print(f"Stuck at: {flag}")
            break
    
    return flag

if __name__ == "__main__":
    solve_char_by_char()
``` 

After running our solver it will output the flag character by character.

    Securinets{9A8B890CEe6F81f3F9407b9DCA94370749817C67FDF387f024DBF2d9C72A3b1B}

***Author: OTC***