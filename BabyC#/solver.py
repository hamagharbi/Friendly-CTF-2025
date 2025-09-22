XOR_CONST = 0x78
MUL = 5
MUL_INV = 205  

enc = bytes([
    0x4B, 0x90, 0x5A, 0xA5, 0x91, 0x8C, 0x3B, 0x22, 0x08,
    0xE6, 0x8B, 0x63, 0xB3, 0x3B, 0x68, 0xA8, 0x72, 0x7C
])

def rot13(s: str) -> str:
    out = []
    for c in s:
        if 'a' <= c <= 'z':
            out.append(chr((ord(c)-97+13) % 26 + 97))
        elif 'A' <= c <= 'Z':
            out.append(chr((ord(c)-65+13) % 26 + 65))
        else:
            out.append(c)
    return ''.join(out)

part1 = rot13("Wh5g_4_")  

part2 = "1337"

part3_bytes = []
for i, e in enumerate(enc):
    t = (e * MUL_INV) & 0xFF              
    t = (t - ((i << 2) & 0xFF)) & 0xFF    
    b = t ^ XOR_CONST                     
    part3_bytes.append(b)

part3 = bytes(part3_bytes).decode('ascii')

flag = f"Securinets{{{part1}{part2}_{part3}}}"
print(flag)