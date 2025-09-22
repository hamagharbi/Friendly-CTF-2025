from binascii import unhexlify

def rc4(key_bytes: bytes, data: bytes) -> bytes:
    S = list(range(256))
    j = 0

    for i in range(256):
        j = (j + S[i] + key_bytes[i % len(key_bytes)]) & 0xFF
        S[i], S[j] = S[j], S[i]

    i = j = 0
    out = bytearray(len(data))
    for n in range(len(data)):
        i = (i + 1) & 0xFF
        j = (j + S[i]) & 0xFF
        S[i], S[j] = S[j], S[i]
        K = S[(S[i] + S[j]) & 0xFF]
        out[n] = data[n] ^ K
    return bytes(out)

key = "SuperSecretKey"
ct_hex = "d9f669e37e14f95bff47d1a3450bf73cc23fb6300f8f5a91dad2db03fbb12ed3fda34e292b2fd5adfc8eefcbcc167939faad9f4dfd85d90ef07a"

key_bytes = key.encode("utf-8")
ct = unhexlify(ct_hex)
flag = rc4(key_bytes, ct)
print(flag.decode("utf-8"))