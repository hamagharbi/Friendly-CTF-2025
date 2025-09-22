using System;
using System.IO;
using System.Numerics;
using System.Security.Cryptography;

class Program
{
    const int BITS_PER_PRIME = 512;
    static readonly int[] EList = { 3, 17, 35, 5, 47, 7, 11, 13, 65535, 65537 };

    static void Main()
    {
        var (n, e) = GenerateRsa(BITS_PER_PRIME);

        if (File.Exists("flag.txt"))
        {
            var flag = File.ReadAllBytes("flag.txt").TrimEndCrLf();
            var pre = PreRsaTransform(flag);
            var m = BigIntFromBigEndian(pre);
            var c = BigInteger.ModPow(m, e, n);

            var nBytes = ToBigEndianUnsigned(n);
            var cBytes = ToBigEndianUnsigned(c);
            var eBytes = ToBigEndianUnsigned(e);
            using var fs = File.Create("flag.txt.rsa");
            fs.Write(IntTo4(nBytes.Length));
            fs.Write(IntTo4(eBytes.Length));
            fs.Write(IntTo4(cBytes.Length));
            fs.Write(nBytes);
            fs.Write(eBytes);
            fs.Write(cBytes);
            Console.WriteLine("Wrote flag.txt.rsa");
        }
        else
        {
            Console.WriteLine("No flag.txt file found.");
        }
    }

    static (BigInteger n, int e) GenerateRsa(int bitsPerPrime)
{
    while (true)
    {
        var e = PickE();
        var p = RandomPrime(bitsPerPrime);
        var q = NextPrime(p + SmallPositive(20));

        var phi = (p - 1) * (q - 1);
        if (BigInteger.GreatestCommonDivisor(phi, e) == 1)
            return (p * q, e);
    }
}


    static byte[] PreRsaTransform(ReadOnlySpan<byte> data)
    {
        int x = RandByte();
        byte[] buf = new byte[data.Length];
        for (int i = 0; i < data.Length; i++)
        {
            int b = data[i];
            b ^= x;
            b = Rol((byte)b, (i + 3) & 7);
            b = SwapNibbles((byte)b);
            if ((i & 1) == 1) b = (~b) & 0xFF;
            b ^= (0x5A ^ ((i * 131) & 0xFF));
            b = (b + x) & 0xFF;
            buf[i] = (byte)b;
        }
        return buf;
    }

    static int PickE() { Span<byte> b = stackalloc byte[4]; RandomNumberGenerator.Fill(b); return EList[(int)(BitConverter.ToUInt32(b) % (uint)EList.Length)]; }
    static int RandByte() { Span<byte> b = stackalloc byte[1]; RandomNumberGenerator.Fill(b); return b[0]; }
    static byte Rol(byte b, int r) => (byte)(((b << r) | (b >> (8 - r))) & 0xFF);
    static byte SwapNibbles(byte b) => (byte)(((b & 0x0F) << 4) | ((b & 0xF0) >> 4));

    static BigInteger NextPrime(BigInteger x)
    {
        if (x < 3) return 3;
        if (x.IsEven) x += 1;
        while (!IsProbablePrime(x)) x += 2;
        return x;
    }
    static BigInteger RandomPrime(int bits)
    {
        while (true) { var x = RandomOdd(bits); if (IsProbablePrime(x)) return x; }
    }
    static BigInteger RandomOdd(int bits)
    {
        int bytes = (bits + 7) / 8; byte[] be = new byte[bytes];
        RandomNumberGenerator.Fill(be);
        int topBits = bits % 8; if (topBits == 0) topBits = 8;
        byte maskTop = (byte)((1 << topBits) - 1);
        be[0] &= maskTop; be[0] |= (byte)(1 << (topBits - 1));
        be[^1] |= 1;
        return BigIntFromBigEndian(be);
    }
    static bool IsProbablePrime(BigInteger n)
    {
        if (n < 2) return false;
        int[] small = {2,3,5,7,11,13,17,19,23,29,31,37};
        foreach (var p in small) { if (n == p) return true; if (n % p == 0) return false; }
        BigInteger d = n - 1; int s = 0; while ((d & 1) == 0) { d >>= 1; s++; }
        ulong[] bases = {2,3,5,7,11,13,17,19,23};
        foreach (ulong a in bases) { if ((BigInteger)a >= n) break; if (!MRRound(n, d, s, a)) return false; }
        return true;
    }
    static bool MRRound(BigInteger n, BigInteger d, int s, ulong a)
    {
        BigInteger x = BigInteger.ModPow(a, d, n);
        if (x == 1 || x == n - 1) return true;
        for (int r = 1; r < s; r++) { x = (x * x) % n; if (x == n - 1) return true; }
        return false;
    }
    static BigInteger SmallPositive(int maxBits)
    {
        int bytes = (maxBits + 7) / 8; byte[] buf = new byte[bytes];
        RandomNumberGenerator.Fill(buf);
        var d = new BigInteger(buf, isUnsigned: true, isBigEndian: true);
        return d == 0 ? 1 : d;
    }

    static BigInteger BigIntFromBigEndian(byte[] be)
    {
        byte[] le = new byte[be.Length + 1];
        for (int i = 0; i < be.Length; i++) le[i] = be[be.Length - 1 - i];
        return new BigInteger(le);
    }
    static byte[] ToBigEndianUnsigned(BigInteger x)
    {
        byte[] le = x.ToByteArray(isUnsigned: false, isBigEndian: false);
        int last = le.Length - 1; while (last > 0 && le[last] == 0x00) last--;
        byte[] be = new byte[last + 1]; for (int i = 0; i <= last; i++) be[i] = le[last - i];
        return be;
    }
    static byte[] IntTo4(int v) => new byte[] { (byte)(v>>24),(byte)(v>>16),(byte)(v>>8),(byte)v };
}

static class BytesExt {
    public static byte[] TrimEndCrLf(this byte[] b)
    {
        int end = b.Length; while (end > 0 && (b[end - 1] == (byte)'\n' || b[end - 1] == (byte)'\r')) end--;
        if (end == b.Length) return b;
        var r = new byte[end]; Buffer.BlockCopy(b, 0, r, 0, end); return r;
    }
}