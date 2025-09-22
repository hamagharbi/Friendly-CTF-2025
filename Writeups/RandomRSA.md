# RandomRSA Writeup
**Description :**
Oops! All your files just got a math problem.

**Attachment:**
[app](../RansomRSA.zip), [flag.txt.rsa](../flag.txt.rsa)

# Solution:

This program is a ransomware with `RSA` written in `c#`.
We use `DnSPY` to decompile it.

```c#
using System;
using System.IO;
using System.Numerics;
using System.Runtime.CompilerServices;
using System.Security.Cryptography;

// Token: 0x02000002 RID: 2
[NullableContext(1)]
[Nullable(0)]
internal class Program
{
	// Token: 0x06000001 RID: 1 RVA: 0x00002048 File Offset: 0x00000248
	private static void Main()
	{
		ValueTuple<BigInteger, int> valueTuple = Program.GenerateRsa(512);
		BigInteger i = valueTuple.Item1;
		int e = valueTuple.Item2;
		if (File.Exists("flag.txt"))
		{
			BigInteger x = BigInteger.ModPow(Program.BigIntFromBigEndian(Program.PreRsaTransform(File.ReadAllBytes("flag.txt").TrimEndCrLf())), e, i);
			byte[] nBytes = Program.ToBigEndianUnsigned(i);
			byte[] cBytes = Program.ToBigEndianUnsigned(x);
			byte[] eBytes = Program.ToBigEndianUnsigned(e);
			using (FileStream fs = File.Create("flag.txt.rsa"))
			{
				fs.Write(Program.IntTo4(nBytes.Length));
				fs.Write(Program.IntTo4(eBytes.Length));
				fs.Write(Program.IntTo4(cBytes.Length));
				fs.Write(nBytes);
				fs.Write(eBytes);
				fs.Write(cBytes);
				Console.WriteLine("Wrote flag.txt.rsa");
				return;
			}
		}
		Console.WriteLine("No flag.txt file found.");
	}

	// Token: 0x06000002 RID: 2 RVA: 0x00002164 File Offset: 0x00000364
	[NullableContext(0)]
	[return: TupleElementNames(new string[]
	{
		"n",
		"e"
	})]
	private static ValueTuple<BigInteger, int> GenerateRsa(int bitsPerPrime)
	{
		int e;
		BigInteger p;
		BigInteger q;
		do
		{
			e = Program.PickE();
			p = Program.RandomPrime(bitsPerPrime);
			q = Program.NextPrime(p + Program.SmallPositive(20));
		}
		while (!(BigInteger.GreatestCommonDivisor((p - 1) * (q - 1), e) == 1L));
		return new ValueTuple<BigInteger, int>(p * q, e);
	}

	// Token: 0x06000003 RID: 3 RVA: 0x000021D0 File Offset: 0x000003D0
	[NullableContext(0)]
	[return: Nullable(1)]
	private unsafe static byte[] PreRsaTransform(ReadOnlySpan<byte> data)
	{
		int x = Program.RandByte();
		byte[] buf = new byte[data.Length];
		for (int i = 0; i < data.Length; i++)
		{
			int b = (int)(*data[i]);
			b ^= x;
			b = (int)Program.Rol((byte)b, i + 3 & 7);
			b = (int)Program.SwapNibbles((byte)b);
			if ((i & 1) == 1)
			{
				b = (~b & 255);
			}
			b ^= (90 ^ (i * 131 & 255));
			b = (b + x & 255);
			buf[i] = (byte)b;
		}
		return buf;
	}

	// Token: 0x06000004 RID: 4 RVA: 0x00002258 File Offset: 0x00000458
	private unsafe static int PickE()
	{
		Span<byte> b = new Span<byte>(stackalloc byte[(UIntPtr)4], 4);
		RandomNumberGenerator.Fill(b);
		return Program.EList[(int)(BitConverter.ToUInt32(b) % (uint)Program.EList.Length)];
	}

	// Token: 0x06000005 RID: 5 RVA: 0x00002290 File Offset: 0x00000490
	private unsafe static int RandByte()
	{
		Span<byte> b = new Span<byte>(stackalloc byte[(UIntPtr)1], 1);
		RandomNumberGenerator.Fill(b);
		return (int)(*b[0]);
	}

	// Token: 0x06000006 RID: 6 RVA: 0x000022B7 File Offset: 0x000004B7
	private static byte Rol(byte b, int r)
	{
		return (byte)(((int)b << r | b >> 8 - r) & 255);
	}

	// Token: 0x06000007 RID: 7 RVA: 0x000022CF File Offset: 0x000004CF
	private static byte SwapNibbles(byte b)
	{
		return (byte)((int)(b & 15) << 4 | (b & 240) >> 4);
	}

	// Token: 0x06000008 RID: 8 RVA: 0x000022E4 File Offset: 0x000004E4
	private static BigInteger NextPrime(BigInteger x)
	{
		if (x < 3L)
		{
			return 3;
		}
		if (x.IsEven)
		{
			x += 1;
		}
		while (!Program.IsProbablePrime(x))
		{
			x += 2;
		}
		return x;
	}

	// Token: 0x06000009 RID: 9 RVA: 0x00002334 File Offset: 0x00000534
	private static BigInteger RandomPrime(int bits)
	{
		BigInteger x;
		do
		{
			x = Program.RandomOdd(bits);
		}
		while (!Program.IsProbablePrime(x));
		return x;
	}

	// Token: 0x0600000A RID: 10 RVA: 0x00002354 File Offset: 0x00000554
	private static BigInteger RandomOdd(int bits)
	{
		byte[] array = new byte[(bits + 7) / 8];
		RandomNumberGenerator.Fill(array);
		int topBits = bits % 8;
		if (topBits == 0)
		{
			topBits = 8;
		}
		byte maskTop = (byte)((1 << topBits) - 1);
		int num = 0;
		array[num] &= maskTop;
		int num2 = 0;
		array[num2] |= (byte)(1 << topBits - 1);
		int num3 = array.Length - 1;
		array[num3] |= 1;
		return Program.BigIntFromBigEndian(array);
	}

	// Token: 0x0600000B RID: 11 RVA: 0x000023C4 File Offset: 0x000005C4
	private static bool IsProbablePrime(BigInteger n)
	{
		if (n < 2L)
		{
			return false;
		}
		foreach (int p in new int[]
		{
			2,
			3,
			5,
			7,
			11,
			13,
			17,
			19,
			23,
			29,
			31,
			37
		})
		{
			if (n == (long)p)
			{
				return true;
			}
			if (n % p == 0L)
			{
				return false;
			}
		}
		BigInteger d = n - 1;
		int s = 0;
		while ((d & 1) == 0L)
		{
			d >>= 1;
			s++;
		}
		foreach (ulong a in new ulong[]
		{
			2UL,
			3UL,
			5UL,
			7UL,
			11UL,
			13UL,
			17UL,
			19UL,
			23UL
		})
		{
			if (a >= n)
			{
				break;
			}
			if (!Program.MRRound(n, d, s, a))
			{
				return false;
			}
		}
		return true;
	}

	// Token: 0x0600000C RID: 12 RVA: 0x000024A4 File Offset: 0x000006A4
	private static bool MRRound(BigInteger n, BigInteger d, int s, ulong a)
	{
		BigInteger x = BigInteger.ModPow(a, d, n);
		if (x == 1L || x == n - 1)
		{
			return true;
		}
		for (int r = 1; r < s; r++)
		{
			x = x * x % n;
			if (x == n - 1)
			{
				return true;
			}
		}
		return false;
	}

	// Token: 0x0600000D RID: 13 RVA: 0x00002510 File Offset: 0x00000710
	private static BigInteger SmallPositive(int maxBits)
	{
		byte[] buf = new byte[(maxBits + 7) / 8];
		RandomNumberGenerator.Fill(buf);
		BigInteger d = new BigInteger(buf, true, true);
		if (!(d == 0L))
		{
			return d;
		}
		return 1;
	}

	// Token: 0x0600000E RID: 14 RVA: 0x00002554 File Offset: 0x00000754
	private static BigInteger BigIntFromBigEndian(byte[] be)
	{
		byte[] le = new byte[be.Length + 1];
		for (int i = 0; i < be.Length; i++)
		{
			le[i] = be[be.Length - 1 - i];
		}
		return new BigInteger(le);
	}

	// Token: 0x0600000F RID: 15 RVA: 0x0000258C File Offset: 0x0000078C
	private static byte[] ToBigEndianUnsigned(BigInteger x)
	{
		byte[] le = x.ToByteArray(false, false);
		int last = le.Length - 1;
		while (last > 0 && le[last] == 0)
		{
			last--;
		}
		byte[] be = new byte[last + 1];
		for (int i = 0; i <= last; i++)
		{
			be[i] = le[last - i];
		}
		return be;
	}

	// Token: 0x06000010 RID: 16 RVA: 0x000025D6 File Offset: 0x000007D6
	private static byte[] IntTo4(int v)
	{
		return new byte[]
		{
			(byte)(v >> 24),
			(byte)(v >> 16),
			(byte)(v >> 8),
			(byte)v
		};
	}

	// Token: 0x04000001 RID: 1
	private const int BITS_PER_PRIME = 512;

	// Token: 0x04000002 RID: 2
	private static readonly int[] EList = new int[]
	{
		3,
		17,
		35,
		5,
		47,
		7,
		11,
		13,
		65535,
		65537
	};
}
```

Based on this decompilation, we will explain this ranomware step by step.


### 1. **RSA Key Generation**
```csharp
private static ValueTuple<BigInteger, int> GenerateRsa(int bitsPerPrime)
{
    int e;
    BigInteger p;
    BigInteger q;
    do
    {
        e = Program.PickE();                    
        p = Program.RandomPrime(bitsPerPrime);  
        q = Program.NextPrime(p + Program.SmallPositive(20)); 
    }
    while (!(BigInteger.GreatestCommonDivisor((p - 1) * (q - 1), e) == 1L));
    return new ValueTuple<BigInteger, int>(p * q, e);
}
```

**Key vulnerability**: The primes `p` and `q` are **very close to each other** since `q = NextPrime(p + small_random_number)`. This makes the RSA vulnerable to **Fermat's factorization attack**.

### 2. **Pre-RSA Transformation**
Before RSA encryption, the data undergoes complex transformations:
```csharp
private static byte[] PreRsaTransform(ReadOnlySpan<byte> data)
{
    int x = Program.RandByte();  
    byte[] buf = new byte[data.Length];
    for (int i = 0; i < data.Length; i++)
    {
        int b = (int)(*data[i]);
        b ^= x;                                    
        b = (int)Program.Rol((byte)b, i + 3 & 7); 
        b = (int)Program.SwapNibbles((byte)b);     
        if ((i & 1) == 1)                          
        {
            b = (~b & 255);                        
        }
        b ^= (90 ^ (i * 131 & 255));              
        b = (b + x & 255);                        
        buf[i] = (byte)b;
    }
    return buf;
}
```

### 3. **File Format**
The encrypted file `flag.txt.rsa` contains:
- **4 bytes**: Length of N (modulus)
- **4 bytes**: Length of e (public exponent) 
- **4 bytes**: Length of ciphertext
- **N bytes**: The modulus N
- **e bytes**: The public exponent e
- **ciphertext bytes**: The encrypted transformed data

### 4. **Exponent Selection**
```csharp
private static readonly int[] EList = new int[]
{
    3, 17, 35, 5, 47, 7, 11, 13, 65535, 65537
};
```

The public exponent is randomly chosen from this list, with some values being **composite numbers** (like 35 = 5×7, 65535 = 3×5×17×257).

Now we analyzed this ransomware we write a python script to decrypt `flag.txt.rsa`.

```py
import math

def parse_challenge(filename: str):
    with open(filename, "rb") as f:
        hdr = f.read(12)
        nlen = int.from_bytes(hdr[0:4], "big")
        elen = int.from_bytes(hdr[4:8], "big")
        clen = int.from_bytes(hdr[8:12], "big")
        nbytes = f.read(nlen)
        ebytes = f.read(elen)
        cbytes = f.read(clen)
        n = int.from_bytes(nbytes, "big")
        e = int.from_bytes(ebytes, "big")
        c = int.from_bytes(cbytes, "big")
        return n, e, c

def fermat_factor(N):
    a = math.isqrt(N) + 1
    while True:
        b2 = a*a - N
        if b2 >= 0:
            b = math.isqrt(b2)
            if b*b == b2:
                return a - b, a + b
        a += 1

def ror(b, r):
    r &= 7
    return ((b >> r) | ((b << (8 - r)) & 0xFF)) & 0xFF

def swap_nibbles(b):
    return ((b & 0x0F) << 4) | ((b & 0xF0) >> 4)

def invert_pre_transform(pre_bytes):
    for x in range(256):
        out = bytearray(len(pre_bytes))
        for i in range(len(pre_bytes)):
            b = (pre_bytes[i] - x) & 0xFF
            b ^= (0x5A ^ ((i * 131) & 0xFF))
            if (i & 1) == 1:
                b = (~b) & 0xFF
            b = swap_nibbles(b)
            b = ror(b, (i + 3) % 8)
            b ^= x
            out[i] = b
        try:
            s = out.decode("utf-8")
            if "Securinets{" in s:
                return s
        except:
            continue
    return None

n, e, c = parse_challenge("flag.txt.rsa")
p, q = fermat_factor(n)
phi = (p - 1) * (q - 1)
d = pow(e, -1, phi)
m = pow(c, d, n)
pre = m.to_bytes((m.bit_length() + 7) // 8, "big")
flag = invert_pre_transform(pre)
print(flag)
```

Running our solver it will output the flag.

    Securinets{RSA_1s_n0t_4_b4d_cho1c3_f0r_4_r4ns0mw4r3_br0!!}

***Author: OTC***