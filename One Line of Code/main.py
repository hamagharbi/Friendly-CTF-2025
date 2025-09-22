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