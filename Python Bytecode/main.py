import hashlib
import re

def main():
    flag = input("Enter the flag: ")
    if len(flag) != 22:
        print("Invalid flag length")
        return
    m = re.fullmatch(r'[^{}]*\{(\d+)\}[^{}]*', flag)
    if not m:
        print("Nahh")
        return
    hash = hashlib.md5(flag.encode()).hexdigest()
    if hash == '12e3b8baeb54f07b1d944e64fbcfb1c8':
        print("Correct flag!")
    else:
        print("Not That!")
        
if __name__ == "__main__":
    main()