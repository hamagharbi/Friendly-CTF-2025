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
