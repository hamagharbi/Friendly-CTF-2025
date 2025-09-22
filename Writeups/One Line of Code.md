# One Line Of Code Writeup
**Description:**
Because sometimes, one line is all it takes to run it all.

**Attachment:**
[to-give](../Line/to_give.py)

## Solution

We notice that our file is a python file. It shows us an obfuscated code in one line. The user must enter the correct flag.

How we can understand this obfuscated code and tranform it into an understandable python code ??

After reading this python line and understanding it, we notice that our python file takes a playload and decode it 10 times in base32 and execute the python code.

All we have to do is decoding our playload in base32. We can use python to decode the playload or use an online decoder like `cyberchef` or `dcode`.

After doing that we get this python code:

```py
import base64
import zlib

def encrypt(data: str) -> str:
    compressed_data = zlib.compress(data.encode('utf-8'))
    encoded_data = base64.b64encode(compressed_data).decode('utf-8')
    return encoded_data

def main():
    flag = input("Let's see your social credit: ")
    result = encrypt(flag)
    if result == "eJwLTk0uLcrMSy0prvaMTy81Li6ON8gzjvcxBBIGafHJBinG8YbF8XkGJfEm8UmG6fEpxiY5tQAbDhLc":
        print("Social Credit +9999999999")
    else:
        print(":(")
    
if __name__ == "__main__":
    main()
```

This python code asks for the flag, it compress the flag with zlib then encodes it with base64 and compares it to this string `eJwLTk0uLcrMSy0prvaMTy81Li6ON8gzjvcxBBIGafHJBinG8YbF8XkGJfEm8UmG6fEpxiY5tQAbDhLc`

Now we can write our python solver:
```py
import base64
import zlib

flag = "eJwLTk0uLcrMSy0prvaMTy81Li6ON8gzjvcxBBIGafHJBinG8YbF8XkGJfEm8UmG6fEpxiY5tQAbDhLc"
flag = zlib.decompress(base64.b64decode(flag)).decode('utf-8')
print(flag)
```

Running our solver it will output the flag:

    Securinets{I_gu3ss_0n3_L1n3_0f_c0d3_1s_n0t_4_b1g_d34l}

***Author: OTC***