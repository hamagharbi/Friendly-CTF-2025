# Coffee Machine Writeup
**Description :**
My coffee machine works fine, unless you try the ‘special blend’ — then it’s too expensive to handle.

nc 20.42.80.181 1338

**Attachment :**
[main](../Coffee%20machine/main)

## Solution

We start by running the command `file` to know the type of our file:

    main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=4c5cb2cfb05d45aff181d9b00fb53c0e1ca33c16, for GNU/Linux 3.2.0, not stripped

It's a linux executable.

We use `IDA` to decompile this program.

```c++
int __fastcall main(int argc, const char **argv, const char **envp)
{
  __int64 v3; // rax
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // rax
  int v17; // [rsp+Ch] [rbp-84h] BYREF
  unsigned int v18; // [rsp+10h] [rbp-80h]
  int v19; // [rsp+14h] [rbp-7Ch]
  FILE *stream; // [rsp+18h] [rbp-78h]
  char s[104]; // [rsp+20h] [rbp-70h] BYREF
  unsigned __int64 v22; // [rsp+88h] [rbp-8h]

  v22 = __readfsqword(0x28u);
  setup();
  v18 = 100;
  while ( 1 )
  {
    banner();
    v3 = std::operator<<<std::char_traits<char>>(&std::cout, "Welcome to the Coffee Shop!");
    std::ostream::operator<<(v3, &std::endl<char,std::char_traits<char>>);
    v4 = std::operator<<<std::char_traits<char>>(&std::cout, "You have $");
    v5 = std::ostream::operator<<(v4, v18);
    std::ostream::operator<<(v5, &std::endl<char,std::char_traits<char>>);
    showMenu();
    std::istream::operator>>(&std::cin, &v17);
    switch ( v17 )
    {
      case 1:
        if ( v18 <= 2 )
          goto LABEL_22;
        v18 -= 3;
        v6 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Espresso!");
        std::ostream::operator<<(v6, &std::endl<char,std::char_traits<char>>);
        continue;
      case 2:
        if ( v18 <= 3 )
          goto LABEL_22;
        v18 -= 4;
        v7 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Latte!");
        std::ostream::operator<<(v7, &std::endl<char,std::char_traits<char>>);
        continue;
      case 3:
        if ( v18 <= 3 )
        {
          v19 = rand() % 10;
          if ( v19 == 6 )
          {
            v18 -= 4;
            v9 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Cappuccino!");
          }
          else
          {
LABEL_14:
            v9 = std::operator<<<std::char_traits<char>>(&std::cout, "Not enough money!");
          }
LABEL_13:
          std::ostream::operator<<(v9, &std::endl<char,std::char_traits<char>>);
        }
        else
        {
          v18 -= 4;
          v8 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Cappuccino!");
          std::ostream::operator<<(v8, &std::endl<char,std::char_traits<char>>);
        }
        break;
      case 4:
        if ( v18 <= 4 )
          goto LABEL_14;
        v18 -= 5;
        v9 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Mocha!");
        goto LABEL_13;
      case 5:
        if ( v18 <= 0x7A0A1EFE )
        {
LABEL_22:
          v14 = std::operator<<<std::char_traits<char>>(&std::cout, "Not enough money!");
          std::ostream::operator<<(v14, &std::endl<char,std::char_traits<char>>);
        }
        else
        {
          v18 -= 2047483647;
          v10 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Surprise!");
          std::ostream::operator<<(v10, &std::endl<char,std::char_traits<char>>);
          stream = fopen("flag.txt", "r");
          if ( stream )
          {
            fgets(s, 100, stream);
            v11 = std::operator<<<std::char_traits<char>>(&std::cout, "Here is your flag: ");
            v12 = std::operator<<<std::char_traits<char>>(v11, s);
            std::ostream::operator<<(v12, &std::endl<char,std::char_traits<char>>);
            fclose(stream);
          }
          else
          {
            v13 = std::operator<<<std::char_traits<char>>(&std::cout, "Flag file not found!");
            std::ostream::operator<<(v13, &std::endl<char,std::char_traits<char>>);
          }
        }
        continue;
      case 6:
        v15 = std::operator<<<std::char_traits<char>>(&std::cout, "Thank you for visiting! Goodbye!");
        std::ostream::operator<<(v15, &std::endl<char,std::char_traits<char>>);
        return 0;
      default:
        continue;
    }
  }
}
```

## Understanding the Coffee Machine Logic

The program implements a coffee shop menu system with the following options:
1. **Espresso** - $3
2. **Latte** - $4  
3. **Cappuccino** - $4
4. **Mocha** - $5
5. **Surprise** - $2047483647 (Special blend)
6. **Exit**

The player starts with $100 (`v18 = 100`).

The key vulnerability lies in **case 3 - Cappuccino**:

```c
case 3:
  if ( v18 <= 3 )
  {
    v19 = rand() % 10;      
    if ( v19 == 6 )         
    {
      v18 -= 4;            
      v9 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Cappuccino!");
    }
    else
    {
      v9 = std::operator<<<std::char_traits<char>>(&std::cout, "Not enough money!");
    }
  }
  else
  {
    v18 -= 4;
    v8 = std::operator<<<std::char_traits<char>>(&std::cout, "Enjoy your Cappuccino!");
  }
```

**The Bug**: When you have ≤ $3 (insufficient funds for Cappuccino), there's still a **1/10 chance** that the program will:
1. **Subtract $4 from your balance anyway**
2. **Give you the Cappuccino**
3. **Cause integer underflow** if your balance goes negative

## Exploitation Strategy

1. **Spend money** until you have ≤ $3
2. **Keep trying to buy Cappuccino** (option 3) until you hit the 1/10 chance
3. **Integer underflow occurs**: `v18` wraps around to a huge positive number
4. **Buy the Special Blend** (option 5) with your newfound wealth.

And it will output the flag.

    Securinets{Ev3n_1nt3g3r_0v3rfl0w_1s_n0t_0nly_pwn_r3l4t3d!!}

***Author: OTC***