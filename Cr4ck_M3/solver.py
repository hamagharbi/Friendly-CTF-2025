def rol8(v, r):
    r &= 7
    return ((v << r) | ((v & 0xFF) >> (8 - r))) & 0xFF

def ror8(v, r):
    r &= 7
    return (((v & 0xFF) >> r) | (v << (8 - r))) & 0xFF

A_REF = [32, 91, 66, 81, 75, 115, 81, 109, 93, 105, 82, 164, 165, 114, 150, 134, 118, 146, 119, 141, 88]
B_REF = [191, 89, 171, 147, 140, 117, 247, 101, 117, 108, 135, 237, 183, 251]
C_REF = [163, 157, 80, 84, 84, 141, 236, 189, 208, 240, 150, 98, 209, 102, 72]

def invA(arr):
    key = b"J4V4"
    out = []
    for i, v in enumerate(arr):

        v = (v - (i*3 + 7)) & 0xFF

        ch = v ^ key[i % len(key)]
        out.append(ch)
    return bytes(out).decode('latin1')

def invB(arr):
    S = [0x0,0xE,0x4,0xD,0x7,0xA,0x1,0x5,0x2,0xF,0xB,0x8,0x3,0x9,0xC,0x6]

    invS = [0]*16
    for i, s in enumerate(S):
        invS[s] = i
    key = b"SbxK"

    out = []
    for i, v in enumerate(arr):

        v = (v - (i*7 + 13)) & 0xFF

        v = ((v << 4) | (v >> 4)) & 0xFF

        hi = (v & 0xF0)
        lo = v & 0x0F
        v = hi | invS[lo]

        ch = v ^ key[i % len(key)]
        out.append(ch & 0xFF)
    return bytes(out).decode('latin1')

def invC(arr):
    mask = [2,3,5,7,11,13,17]
    out = []
    for i, v in enumerate(arr):

        v = rol8(v, (i % 7) + 1)

        v = (v - 17) & 0xFF

        ch = v ^ mask[i % len(mask)]
        out.append(ch & 0xFF)
    return bytes(out).decode('latin1')

partA = invA(A_REF)                   
partB = invB(B_REF)                   
partC = invC(C_REF)                   

flag = partA + partB + partC
print("Part A:", partA)
print("Part B:", partB)
print("Part C:", partC)
print("Flag  :", flag)