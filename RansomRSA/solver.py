import math

def parse_challenge(filename: str):
    with open(filename, "rb") as f:
        hdr = f.read(12)
        nlen = int.from_bytes(hdr[0:4], "big")
        elen = int.from_bytes(hdr[4:8], "big")
        clen = int.from_bytes(hdr[8:12], "big")
        nbytes = f.read(nlen)
        ebytes = f.read(elen)
        cbytes = f.read(clen)
        n = int.from_bytes(nbytes, "big")
        e = int.from_bytes(ebytes, "big")
        c = int.from_bytes(cbytes, "big")
        return n, e, c

def fermat_factor(N):
    a = math.isqrt(N) + 1
    while True:
        b2 = a*a - N
        if b2 >= 0:
            b = math.isqrt(b2)
            if b*b == b2:
                return a - b, a + b
        a += 1

def ror(b, r):
    r &= 7
    return ((b >> r) | ((b << (8 - r)) & 0xFF)) & 0xFF

def swap_nibbles(b):
    return ((b & 0x0F) << 4) | ((b & 0xF0) >> 4)

def invert_pre_transform(pre_bytes):
    for x in range(256):
        out = bytearray(len(pre_bytes))
        for i in range(len(pre_bytes)):
            b = (pre_bytes[i] - x) & 0xFF
            b ^= (0x5A ^ ((i * 131) & 0xFF))
            if (i & 1) == 1:
                b = (~b) & 0xFF
            b = swap_nibbles(b)
            b = ror(b, (i + 3) % 8)
            b ^= x
            out[i] = b
        try:
            s = out.decode("utf-8")
            if "Securinets{" in s:
                return s
        except:
            continue
    return None

n, e, c = parse_challenge("flag.txt.rsa")
p, q = fermat_factor(n)
phi = (p - 1) * (q - 1)
d = pow(e, -1, phi)
m = pow(c, d, n)
pre = m.to_bytes((m.bit_length() + 7) // 8, "big")
flag = invert_pre_transform(pre)
print(flag)