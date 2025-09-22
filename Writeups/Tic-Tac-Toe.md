# Tic-Tac-Toe Writeup
**Description :**
All you have to do is win 10,000 games of Tic-Tac-Toe… easy, right?

**Attachment :**
[task](../Tic-Tac-Toe/task.exe)

## Solution

We use `DIE` to know the type of our file:

![task](../Screenshots/task.png)

It's a windows executable packed with `UPX`.

So as usual we try to unpack this program by typing this command:

    upx -d task.exe

But wait, the output is not as usual:

    upx: task.exe: CantUnpackException: file is modified/hacked/protected; take care!!!

    Unpacked 0 files.

The program cannot be unpacked because **the hex has been modified**. We need to fix the modified bytes before we can successfully unpack the UPX-packed executable.

But how can we know the modified bytes of the program ??

To show that, we type `strings` to check which bytes got modified.

```bash
!This program cannot be run in DOS mode.
UPX0
UPX1
UPX2
4.22
???!
FtI=
*(cK
1O`_
t       0;
xf^D
12346M
456789
 ad9
`A8,
)vU.K
7  t2
hsowo
        8le
[^_]
Nx[uYM D
,0bw
]]\}#X{
0'0X
1X(,
5Jqb
LlD)
H"J%7t-
u       ;ec
l$ V@
$5]"
@c0H
<`-q2
Z0F8
m^s.
|Pfo
~.]%*
a<LCQ
;\:tO
7u=Q
WKv !
 b't
L[l
|`[}
[vs74!
BkSQ
,:?"7
XFct
-p5p
=Q!8
drq~"
}rO2
T<1     :j
3~\*G
NxW& <}r<,u
@Ju;
Dx$u
esu
!       }[N
:aPt
F&0c
k*aG
F"HD[
p :`
w AV
8yqo
pRq)Jk
#Z<$)1
.0nl
'ALQ
;GVr
q^d:
+l4f=
DF$X9
KFt1
~+t_
KY0j
$@/j
e":j
%Z8
taM4
2xtp
lhd`
 \XT2
e_$`pH2
libgcc_s_
dw2-1.dll
__register_frame_infoml
6;Jv_R%Classescv
Cong5tu
s! HN ( your fn
g: %s
cl1P
MMchEd[w
ew aV(|
 gG. Pro
 c3ecu;ve
#Noe
 mTe%Z(s) tow
al      heh.
art
=nex
|und..
uYQuEy
byZ`
ck%p
3Unknow
3bia+
32uR
.(GNU
?7@{5
+.j c
?, N
[XB(
+`gL
ls      F
(CN
aH3T
nU o1F
[W@O
\L6l
#B?|
?t/D'
4M.:DNZb4M
4lv~
TUYp
DeleteCriticalSec
FindC
reeLib
rary
GnComma!
La:ErXr
odu7H!l
Leav
oac/]
d~NSUnh\d
lsnV<u
\7|tJ
CA__g2
mb_cur
nv:on
sC{oo6_ap
]rno
lpath
sc4U5p+<s
2`abO
memcpy
(loiYsig
Lim-s7w
v,viO
ll{Z2
.rlB
@.eh
XPTPSW
YIPj
KERNEL32.DLL
msvcrt.dll
ExitProcess
GetProcAddress
LoadLibraryA
VirtualProtect
_iob
```

It's very confusing to know which bytes to modify but there is an ida and it consists of creating a simple program and pack it with `UPX`.

This is `strings` of a simple Hello World program packed by UPX.

```bash
!This program cannot be run in DOS mode.
UPX0
UPX1
UPX2
4.22
UPX!
FtI=
 pJB
*(cK
1OP_
t       0;
Wp?+,
\(=4
Ec\p
[uYM
{'5{a!{\
di}<
L=dd
=A?8
H"J%*
        ;ec
J+dc
l$ V@
{c0H
m^s.
Pj8X
Zt-f
a<LCZ
;\:t
u=Q'
WKv2
/4 }
xr`-
V&-I<lY
XFct
)%3]
\\q~"
lxW&
 <}r<,u@Ju;
Dx$u
DZO2
Muep
s-}l
:w A
#8Q@
8yq_
:Q@*
5107
Z<$)1
tb      8\
q^?a
DF$X9
]Ft1
~e+t_
Y0ja
D2:R
O$<X
pbCxd
,_wL8
dlhd
`\XT
APLHd
840A
d,(x)SG
tO]]
libgcc_s_dw2-1.dll
__register_frame_info
@j:6;Jv
_R%ClassescHe
World!s0
M<gw runtiI
 failu]:
  VirtualQuA
}s at
dd-\
3Unknown poudj
oc&io
ol v
3bil
rka+ze.
32u.?GC
C: (GNU)
n7@{5
X7h+
$7!]
B7l+C
:s!E
9PC>
Ka"wc
[i ]
(C;%t7
tG|I
 o1F
aW@O
#B?V
'+XRj
?t/T'
>J\lzM
",64M
4>HR^h
DeleteCrn&
iticalSec
FindClose
reeLibrary
~Comma!
:ErXr
Modu7H!$
Leav
oad~Nmm
SUnh\d
TlsnV<
 8A__g2
mb_cur
env:on
o;fm
9t_ap
lpath-
sc4Ugn
memcp
Z."XloE5
vsig
C"wp
Hvf?T
EN1t.
PKOA
2'@.eh
F'BD
XPTPSW
YIPj
KERNEL32.DLL
msvcrt.dll
ExitProcess
GetProcAddress
LoadLibraryA
VirtualProtect
_iob
```

As we see can notice what are the modified bytes.

- For our Tic-Tac-Toe : ???!
- For the Hello World : UPX!

As we see the difference we can now edit it with `hexeditor`.

![task1](../Screenshots/task1.png)

After modifying those bytes we can now unpack the program:

    upx -d task.exe

As we see the program has now been unpacked:

    Unpacked 1 file.

Now we use `IDA` to decompile the program.

```c
int sub_402037()
{
  __time32_t v0; // eax
  int v2; // [esp+18h] [ebp-8h]
  int v3; // [esp+1Ch] [ebp-4h]

  sub_402670();
  v0 = time(0);
  srand(v0);
  while ( 1 )
  {
    sub_4016DB();
    if ( dword_408020 == 1 )
    {
      ++dword_408024;
    }
    else
    {
      if ( dword_408024 > 0 )
        puts("You lost or drew a game. Progress reset.");
      dword_408024 = 0;
    }
    printf("Progress: %d/%d consecutive wins\n", dword_408024, 10000);
    if ( dword_408024 >= 10000 )
      break;
    v3 = 10000 - dword_408024;
    if ( 10000 - dword_408024 < 0 )
      v3 = 0;
    printf("Note: Win %d more consecutive game(s) to reveal the flag.\n", v3);
    printf("Press Enter to start the next round...");
    do
      v2 = getchar();
    while ( v2 != 10 && v2 != -1 );
    getchar();
  }
  sub_401677();
  return 0;
}
```

This decompiled code reveals the main challenge logic:

1. **Initialization**: The program seeds the random number generator with current time
2. **Game Loop**: Enters an infinite loop where:
   - `sub_4016DB()` - Plays a single Tic-Tac-Toe game
   - `dword_408020` - Stores the game result (1 = win, 0 = loss/draw)
   - `dword_408024` - Tracks consecutive wins counter

3. **Win Tracking Logic**:
   - If you **win** (`dword_408020 == 1`): Increment win counter (`dword_408024++`)
   - If you **lose or draw**: Reset win counter to 0 and show "Progress reset"

4. **Victory Condition**: You need **10,000 consecutive wins** to get the flag
   - When `dword_408024 >= 10000`, the loop breaks
   - `sub_401677()` is called (likely displays the flag)

Looking at the function that displays the flag:

```c
int sub_401677()
{
  int result; // eax
  char v1[136]; // [esp+10h] [ebp-88h] BYREF

  result = dword_408024;
  if ( dword_408024 >= 10000 )
  {
    memset(v1, 0, 0x80u);
    sub_401460(v1, 128);
    return printf("\nCongratulations! Here is your flag: %s\n", v1);
  }
  return result;
}
```

This function:
1. **Checks the win counter**: `if ( dword_408024 >= 10000 )`
2. **Initializes a buffer**: `memset(v1, 0, 0x80u)` - clears 128 bytes
3. **Generates the flag**: `sub_401460(v1, 128)` - decrypts/generates the flag
4. **Displays the flag**: `printf("\nCongratulations! Here is your flag: %s\n", v1)`

We need to modify the binary to make the flag accessible. There are several approaches:

### Method 1: Patch the Win Counter Check
Modify the condition `if ( dword_408024 >= 10000 )` to always be true or use a smaller number.

### Method 2: Directly Jump to Flag Function
Patch the main loop to immediately call `sub_401677()` regardless of wins.

### Method 3: Modify the Required Wins
Change the hardcoded value `10000` to `1` or `0` in the binary.


Once patched, running the modified program and winning a single game will reveal the flag through the `sub_401677()` function.

![task2](../Screenshots/task2.png)

And this is our flag:
```
Securinets{P4tch1ng_1s_4_cr4zy_t3chn1qu3_t0_byp4ss!!}
```

That's it for our beginner friendly CTF, hopefully you like my writeups and have fun reading them, see you in next opportunities and thank you !!

***Author: OTC***