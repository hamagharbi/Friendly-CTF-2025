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