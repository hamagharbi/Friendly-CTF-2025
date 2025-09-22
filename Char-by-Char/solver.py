from pwn import *
import string
import time

context.log_level = "error"

def solve_char_by_char():
    charset = "Securinets{}" + string.ascii_letters + string.digits + "_"
    flag = ""
    
    while True:
        found = False
        for c in charset:
            try:
                p = remote("20.42.80.181", 1337)
                
                for known_char in flag:
                    p.recvuntil(b"> ")
                    p.sendline(known_char.encode())
                    response = p.recvline(timeout=0.05)
                    if b"Incorrect" in response:
                        p.close()
                        break
                
                p.recvuntil(b"> ")
                p.sendline(c.encode())
                response = p.recvline(timeout=2)
                
                if b"Correct!" in response:
                    flag += c
                    print(f"Found: {flag}")
                    found = True
                    p.close()
                    if c == '}':
                        print(f"Final flag: {flag}")
                        return flag
                    break
                    
                p.close()
                time.sleep(0.1)
                
            except:
                continue
                
        if not found:
            print(f"Stuck at: {flag}")
            break
    
    return flag

if __name__ == "__main__":
    solve_char_by_char()