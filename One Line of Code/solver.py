import base64
import zlib

flag = "eJwLTk0uLcrMSy0prvaMTy81Li6ON8gzjvcxBBIGafHJBinG8YbF8XkGJfEm8UmG6fEpxiY5tQAbDhLc"
flag = zlib.decompress(base64.b64decode(flag)).decode('utf-8')
print(flag)