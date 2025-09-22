# Python Bytecode Writeup
**Description :**
Not as a common python file you know.

**Attachment :**
[to-give](../Python%20Bytecode/__pycache__/task.pyc)

## Solution

A .pyc file is a Python compiled file that contains bytecode, which is a low-level representation of your Python source code. While Python is often referred to as an interpreted language, it actually goes through a two-step process: compilation and interpretation. Here's a more detailed explanation of what a .pyc file is and why it’s generated.

So in this case we will use [PyLingual](https://pylingual.io/) to decompile our file and extract the source code or we can use `marshal` and `dis` to disassemble this file.

```py
import marshal
import dis
f = open('task.pyc', 'rb')
data = f.read()
f.close()
code = marshal.loads(data[16:])
dis.dis(code)
```

And it will output the disassembly of this file:

```py
0 LOAD_CONST 0 (0)
2 LOAD_CONST 1 (None)
4 IMPORT_NAME 0 (hashlib)
6 STORE_NAME 0 (hashlib)

8 LOAD_CONST 0 (0)
10 LOAD_CONST 1 (None)
12 IMPORT_NAME 1 (re)
14 STORE_NAME 1 (re)

16 LOAD_CONST 2 (code object main)
18 MAKE_FUNCTION
20 STORE_NAME 2 (main)

22 LOAD_NAME 3 (__name__)
24 LOAD_CONST 3 ("__main__")
26 COMPARE_OP 88 (==)
28 POP_JUMP_IF_FALSE 8 (to 38)

30 LOAD_NAME 2 (main)
32 PUSH_NULL
34 CALL 0
36 POP_TOP
38 RETURN_CONST 1 (None)

40 RETURN_CONST 1 (None)


0 LOAD_GLOBAL 1 (NULL + input)
2 LOAD_CONST 1 ("Enter the flag: ")
4 CALL 1
6 STORE_FAST 0 (flag)

8 LOAD_GLOBAL 3 (NULL + len)
10 LOAD_FAST 0 (flag)
12 CALL 1
14 LOAD_CONST 2 (22)
16 COMPARE_OP 119 (!=)
18 POP_JUMP_IF_FALSE 12 (to 28)

20 LOAD_GLOBAL 5 (NULL + print)
22 LOAD_CONST 3 ("Invalid flag length")
24 CALL 1
26 POP_TOP

28 RETURN_CONST 0 (None)

30 LOAD_GLOBAL 6 (re)
32 LOAD_ATTR 8 (fullmatch)
34 PUSH_NULL
36 LOAD_CONST 4 ("[^{}]*\\{(\\d+)\\}[^{}]*")
38 LOAD_FAST 0 (flag)
40 CALL 2
42 STORE_FAST 1 (m)

44 LOAD_FAST 1 (m)
46 TO_BOOL
48 POP_JUMP_IF_TRUE 12 (to 58)

50 LOAD_GLOBAL 5 (NULL + print)
52 LOAD_CONST 5 ("Nahh")
54 CALL 1
56 POP_TOP

58 RETURN_CONST 0 (None)

60 LOAD_GLOBAL 10 (hashlib)
62 LOAD_ATTR 12 (md5)
64 PUSH_NULL
66 LOAD_FAST 0 (flag)
68 LOAD_ATTR 15 (NULL|self + encode)
70 CALL 0
72 CALL 1
74 LOAD_ATTR 17 (NULL|self + hexdigest)
76 CALL 0
78 STORE_FAST 2 (hash)

80 LOAD_FAST 2 (hash)
82 LOAD_CONST 6 ("12e3b8baeb54f07b1d944e64fbcfb1c8")
84 COMPARE_OP 88 (==)
86 POP_JUMP_IF_FALSE 12 (to 96)

88 LOAD_GLOBAL 5 (NULL + print)
90 LOAD_CONST 7 ("Correct flag!")
92 CALL 1
94 POP_TOP
96 RETURN_CONST 0 (None)

98 LOAD_GLOBAL 5 (NULL + print)
100 LOAD_CONST 8 ("Not That!")
102 CALL 1
104 POP_TOP
106 RETURN_CONST 0 (None)
```

Based on this disassembly, the program checks if the flag length is equal to 22 then it checks if inside the brackets are all digits then the flag is being hashed with `md5` and checks if the hash is equal to **12e3b8baeb54f07b1d944e64fbcfb1c8**.

Key properties of hash functions:
- **Deterministic**: Same input always produces the same hash
- **One-way**: It's computationally infeasible to reverse (find input from hash)
- **Avalanche effect**: Small input changes cause drastically different hashes

A **hash function** is a mathematical function that takes an input (of any size) and produces a fixed-size string of bytes. In this case, **MD5** (Message Digest Algorithm 5) always produces a 128-bit (32 hexadecimal character) hash regardless of input size.


Since we know the flag format **Securinets{}**, that accounts for 12 characters, leaving exactly **10 digits** inside the braces to reach the total length of 22.

Since we can't reverse the MD5 hash, we need to brute force the 10-digit number inside the braces:

- **Search space**: 10-digit numbers from `0000000000` to `9999999999`
- **Total combinations**: 10^10 = 10 billion possibilities
- **Format**: `Securinets{XXXXXXXXXX}` where X represents the unknown digits

Given the massive search space of 10 billion combinations, we need an efficient approach. **We use C** for this brute force attack because:

- **Compiled Language**: C compiles to optimized machine code, making it significantly faster than interpreted languages
- **Performance**: C can handle millions of hash computations per second
- **Efficiency**: Direct memory management and minimal overhead make it ideal for computationally intensive tasks like brute forcing

Here's our C brute force solver:

```c
#include <stdio.h>
#include <string.h>
#include <openssl/md5.h>

int main() {
    const char *prefix = "Securinets{";
    const char *suffix = "}";
    const char *target_hash = "12e3b8baeb54f07b1d944e64fbcfb1c8";

    char candidate[32];
    strcpy(candidate, prefix);
    int prefix_len = strlen(prefix);
    candidate[prefix_len + 10] = '}';   
    candidate[prefix_len + 11] = '\0';

    unsigned char digest[MD5_DIGEST_LENGTH];
    char md5string[MD5_DIGEST_LENGTH*2 + 1];

    for (long long i = 0; i < 10000000000LL; i++) {
        long long n = i;
        for (int pos = 9; pos >= 0; pos--) {
            candidate[prefix_len + pos] = '0' + (n % 10);
            n /= 10;
        }

        MD5((unsigned char*)candidate, prefix_len + 11, digest);

        for (int j = 0; j < MD5_DIGEST_LENGTH; j++) {
            sprintf(&md5string[j*2], "%02x", digest[j]);
        }

        if (strcmp(md5string, target_hash) == 0) {
            printf("FOUND : %s\n", candidate);
            return 0;
        }

        if (i % 100000000 == 0) { 
            printf("Checked %lldM...\n", i/1000000);
        }
    }

    printf("Not found.\n");
    return 1;
}
```

Running our solver and waiting at least 15 minutes it will output the flag:

    Securinets{5413608961}

***Author: OTC***