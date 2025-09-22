# Randshifty Writeup
**Description:**
Because nothing says random like being guessable.

**Attachment:**
[to-give](../RandShifty/main.py)

# Solution

We are given this python file:

```py
A = 1664525
C = 1013904223
M = 2**32  
SEED = ? # Not this time

enc_flag = [99, 171, 131, 208, 106, 157, 234, 136, 99, 58, 220, 38, 1, 173, 2, 1, 196, 231, 142, 148, 119, 61, 203, 245, 118, 4, 224, 163, 135, 67, 246, 12, 189, 69, 210, 245, 151, 24, 114, 13, 132, 87, 82, 43, 146, 246, 144, 180]

def next(x):
    return (A * x + C) % M

def randbyte(state):
    return (state >> 16) & 0xFF

def check_flag(flag: str) -> bool:
    if len(flag) != len(enc_flag):
        return False
    x = SEED
    val = []
    for i in range(len(flag)):
        r = randbyte(x)
        x = next(x)
        t = (ord(flag[i]) + r) & 0xFF
        val.append((t ^ i) & 0xFF)
    return val == enc_flag

def main():
    flag = input("Enter the flag: ").rstrip("\n")
    if (check_flag(flag)):
        print("Correct flag!")
    else:
        print("Wrong flag!")

if __name__ == "__main__":
    main()
```

For each character in the flag:
1. Generate a random byte `r` from the current LCG state
2. Add `r` to the ASCII value of the character: `t = (char + r) % 256`
3. XOR the result with the character's position: `encrypted = (t ^ position) % 256`
4. Advance the LCG to the next state

The weakness is that we don't know the SEED, but we can work backwards since:
- We know the encrypted flag bytes
- We know the encryption algorithm
- LCGs are predictable once we know the parameters.

Instead of brute-forcing the seed, we can exploit the structure of the LCG to directly recover the internal state. Since we know the flag format is `Securinets{}`, we can:

1. **Extract the keystream bytes** from the known prefix by reversing the encryption
2. **Reconstruct the LCG state** using the mathematical properties of the generator
3. **Decrypt the entire flag** using the recovered state

The `randbyte()` function extracts bits 16-23 from the LCG state. This means if we know several consecutive random bytes, we can reconstruct the original 32-bit state by trying different combinations for the unknown bits.

For an LCG state `x0`, the structure is: `x0 = (h0<<24) | (r0<<16) | y0` where:
- `r0` is the known random byte (bits 16-23)
- `h0` is the unknown high byte (bits 24-31) - only 7 bits due to modulo constraints
- `y0` is the unknown low 16 bits (bits 0-15)

And this is the solver:
```py
A = 1664525
C = 1013904223
M = 2**32 

enc_flag = [99, 171, 131, 208, 106, 157, 234, 136, 99, 58, 220, 38, 1, 173, 2, 1, 196, 231, 142, 148, 119, 61, 203, 245, 118, 4, 224, 163, 135, 67, 246, 12, 189, 69, 210, 245, 151, 24, 114, 13, 132, 87, 82, 43, 146, 246, 144, 180]


KNOWN_PREFIX = "Securinets{"

def lcg_next(x): return (A * x + C) % M
def rand_byte(x): return (x >> 16) & 0xFF

def recover_r_from_known_prefix(enc, known_prefix):
    r = []
    for i, ch in enumerate(known_prefix):
        t = enc[i] ^ i
        r.append((t - ord(ch)) & 0xFF)
    return r

def recover_x0_from_rprefix(r_bytes, max_depth_check=6):

    r0, r1 = r_bytes[0], r_bytes[1]
    KH = ((A << 24) % M)

    for y0 in range(0, 1 << 16):
        base1 = (A * (((r0 << 16) | y0) % M) + C) % M

        for h0 in range(128):
            x1 = (base1 + (KH * h0) % M) % M
            if ((x1 >> 16) & 0xFF) != r1:
                continue

            ok = True
            x = x1
            for j in range(2, min(len(r_bytes), max_depth_check)):
                x = lcg_next(x)
                if rand_byte(x) != r_bytes[j]:
                    ok = False
                    break
            if not ok:
                continue

            x0 = ((h0 << 24) | (r0 << 16) | y0)
            test = []
            xt = x0
            for _ in range(len(r_bytes)):
                test.append(rand_byte(xt))
                xt = lcg_next(xt)
            if test == r_bytes[:len(test)]:
                return x0
    return None

def decrypt_with_x0(enc):
    x = x0
    out = []
    for i, e in enumerate(enc):
        r = rand_byte(x)
        x = lcg_next(x)
        t = e ^ i
        out.append((t - r) & 0xFF)
    return bytes(out)

r_prefix = recover_r_from_known_prefix(enc_flag, KNOWN_PREFIX)

x0 = recover_x0_from_rprefix(r_prefix, max_depth_check=min(10, len(r_prefix)))
print(f"Recovered x0 = {x0} (0x{x0:08x})")

flag = decrypt_with_x0(enc_flag)
try:
    print("Flag:", flag.decode())
except UnicodeDecodeError:
    print("Flag (bytes):", flag)
```

Running our solver will give us the flag:

    Securinets{Ju5t_S0m3_Sh1ft_Op3r4t1on5_4nd_PRNG!}

***Author: OTC***