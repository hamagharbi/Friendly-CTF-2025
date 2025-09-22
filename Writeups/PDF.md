# PDF Writeup
**Description :**
Looks like a normal document… until it isn’t.

**Attachment :**
[PDF](../PDF/to-give.pdf)

## Solution

At first glance, it looks like a normal PDF file. However, when we open the document, **a window appears asking for the flag**. This indicates that the PDF contains embedded JavaScript or form elements that create an interactive prompt.

![PDF](../Screenshots/PDF.png)

This behavior suggests the PDF is not just a static document, but rather contains:
- **Embedded JavaScript** that executes when the PDF is opened
- **Interactive form elements** that prompt for user input
- **Hidden validation logic** that checks the entered flag

We can extract the javascript code by typing this command, before that we should install pdfinfo.

    sudo apt install pdfinfo

Then we type:

    pdfinfo -js to-give.pdf

It will output this obfuscated javascript:
```js
(function(_0x49eacb,_0x11a411){var _0x1d2b8b=_0x3ae4,_0x4bd1ea=_0x49eacb();while(!![]){try{var _0x52209a=-parseInt(_0x1d2b8b(0x7b))/0x1+parseInt(_0x1d2b8b(0x76))/0x2*(-parseInt(_0x1d2b8b(0x7a))/0x3)+parseInt(_0x1d2b8b(0x72))/0x4+-parseInt(_0x1d2b8b(0x7c))/0x5*(-parseInt(_0x1d2b8b(0x78))/0x6)+parseInt(_0x1d2b8b(0x80))/0x7+-parseInt(_0x1d2b8b(0x70))/0x8*(-parseInt(_0x1d2b8b(0x77))/0x9)+-parseInt(_0x1d2b8b(0x79))/0xa*(-parseInt(_0x1d2b8b(0x75))/0xb);if(_0x52209a===_0x11a411)break;else _0x4bd1ea['push'](_0x4bd1ea['shift']());}catch(_0x37fdf2){_0x4bd1ea['push'](_0x4bd1ea['shift']());}}}(_0x31ec,0xead7f),(function(){var _0x3811b0=_0x3ae4,_0x2b2a14='SuperSecretKey',_0x51a935=_0x3811b0(0x71),_0x49cab5=0x3a;function _0x37cc78(_0x8578){var _0x25fd6a=_0x3811b0,_0x510550=new Array(_0x8578['length']);for(var _0x5e2865=0x0;_0x5e2865<_0x8578[_0x25fd6a(0x81)];_0x5e2865++)_0x510550[_0x5e2865]=_0x8578[_0x25fd6a(0x7e)](_0x5e2865)&0xff;return _0x510550;}function _0x20972d(_0xcb6682){var _0xa235c7=_0x3811b0,_0x14c7fb='';for(var _0x5bb036=0x0;_0x5bb036<_0xcb6682[_0xa235c7(0x81)];_0x5bb036++){var _0x1371f1=_0xcb6682[_0x5bb036]&0xff;_0x14c7fb+=(_0x1371f1>>>0x4)[_0xa235c7(0x83)](0x10)+(_0x1371f1&0xf)['toString'](0x10);}return _0x14c7fb;}function _0xe97cb5(_0x4f81ef,_0x35fb8b){var _0x4c3444=_0x3811b0,_0x10144d=[],_0x5eb33,_0x939629=0x0,_0x598081=new Array(_0x35fb8b[_0x4c3444(0x81)]);for(_0x5eb33=0x0;_0x5eb33<0x100;_0x5eb33++)_0x10144d[_0x5eb33]=_0x5eb33;for(_0x5eb33=0x0;_0x5eb33<0x100;_0x5eb33++){_0x939629=_0x939629+_0x10144d[_0x5eb33]+_0x4f81ef['charCodeAt'](_0x5eb33%_0x4f81ef['length'])&0xff;var _0x1b5e76=_0x10144d[_0x5eb33];_0x10144d[_0x5eb33]=_0x10144d[_0x939629],_0x10144d[_0x939629]=_0x1b5e76;}_0x5eb33=0x0,_0x939629=0x0;for(var _0x974f00=0x0;_0x974f00<_0x35fb8b[_0x4c3444(0x81)];_0x974f00++){_0x5eb33=_0x5eb33+0x1&0xff,_0x939629=_0x939629+_0x10144d[_0x5eb33]&0xff;var _0xedc34b=_0x10144d[_0x5eb33];_0x10144d[_0x5eb33]=_0x10144d[_0x939629],_0x10144d[_0x939629]=_0xedc34b;var _0x8d83e1=_0x10144d[_0x10144d[_0x5eb33]+_0x10144d[_0x939629]&0xff];_0x598081[_0x974f00]=_0x35fb8b[_0x974f00]^_0x8d83e1;}return _0x598081;}var _0x2a359a=app['response']({'cTitle':_0x3811b0(0x7d),'cQuestion':_0x3811b0(0x7f),'bPassword':![]});if(_0x2a359a==null)return;if(_0x2a359a[_0x3811b0(0x81)]!==_0x49cab5){app[_0x3811b0(0x82)]({'cMsg':_0x3811b0(0x74),'nIcon':0x0,'nType':0x0,'cTitle':_0x3811b0(0x7d)});return;}var _0x4c9b71=_0x20972d(_0xe97cb5(_0x2b2a14,_0x37cc78(_0x2a359a)));_0x4c9b71===_0x51a935?app[_0x3811b0(0x82)]({'cMsg':_0x3811b0(0x73),'nIcon':0x3,'nType':0x0,'cTitle':_0x3811b0(0x7d)}):app[_0x3811b0(0x82)]({'cMsg':_0x3811b0(0x74),'nIcon':0x0,'nType':0x0,'cTitle':_0x3811b0(0x7d)});}()));function _0x3ae4(_0x6bfda7,_0x55396e){var _0x31ec1a=_0x31ec();return _0x3ae4=function(_0x3ae402,_0x4ca30d){_0x3ae402=_0x3ae402-0x70;var _0x51ec7c=_0x31ec1a[_0x3ae402];return _0x51ec7c;},_0x3ae4(_0x6bfda7,_0x55396e);}function _0x31ec(){var _0x5ef158=['d9f669e37e14f95bff47d1a3450bf73cc23fb6300f8f5a91dad2db03fbb12ed3fda34e292b2fd5adfc8eefcbcc167939faad9f4dfd85d90ef07a','3863324vKbYlf','Correct\x20flag!','Wrong\x20flag!','187ebqJAY','6274fFCqQM','4123755MWGpih','193428xXqvwp','711190JxqKuA','1581xRRHgo','1721943IEkFBJ','30BvcEok','PDF','charCodeAt','Enter\x20the\x20flag:','7366723hXEsch','length','alert','toString','16Qqqwyp'];_0x31ec=function(){return _0x5ef158;};return _0x31ec();}
```

We can notice that from this obfuscated javascript that the program implements an **RC4 encryption-based flag validation system**. The deobfuscated code reveals that it prompts for a flag input, checks if the length equals 58 characters, then encrypts the input using RC4 with the key "SuperSecretKey" and compares the resulting hex output against a hardcoded ciphertext **d9f669e37e14f95bff47d1a3450bf73cc23fb6300f8f5a91dad2db03fbb12ed3fda34e292b2fd5adfc8eefcbcc167939faad9f4dfd85d90ef07a**. To solve this challenge, we need to reverse the RC4 encryption by decrypting the given ciphertext with the known key to recover the original 58-character flag, since RC4 is symmetric and the same operation with the same key will decrypt the data back to plaintext.

Now we can write our python solver:
```py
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
```

Running our solver it will give us the flag.

    Securinets{B3w4r3_0f_PDF_S0m3t1m3s_1t_C4n_C0nta1n_M4lw4r3}

***Author: OTC***