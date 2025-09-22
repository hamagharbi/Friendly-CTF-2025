# Baby C# Writeup
**Description:**
Let's get rid of these python and c programs and find something new.

**Attachment:**
[task](../BabyC#/MyProject.zip)

## Solution

C# doesn’t compile directly to machine code like C/C++. Instead, it compiles to CIL (Common Intermediate Language), which is a high-level, human-readable bytecode used by the .NET runtime.

This IL retains a lot of high-level information, such as:

1. Method names

2. Class structures

3. Property names

4. Even variable names (unless obfuscated)

We unzip our file then We use a tool named `dnSpy` to decompile `MyProject.dll` file:

```c#
using System;
using System.Runtime.CompilerServices;

namespace REV
{
	// Token: 0x02000002 RID: 2
	[NullableContext(1)]
	[Nullable(0)]
	internal class Program
	{
		// Token: 0x06000001 RID: 1 RVA: 0x00002050 File Offset: 0x00000250
		private static string Rot13(string input)
		{
			char[] array = input.ToCharArray();
			for (int i = 0; i < array.Length; i++)
			{
				char c = array[i];
				bool flag = c >= 'a' && c <= 'z';
				if (flag)
				{
					c = (c - 'a' + '\r') % '\u001a' + 'a';
				}
				else
				{
					bool flag2 = c >= 'A' && c <= 'Z';
					if (flag2)
					{
						c = (c - 'A' + '\r') % '\u001a' + 'A';
					}
				}
				array[i] = c;
			}
			return new string(array);
		}

		// Token: 0x06000002 RID: 2 RVA: 0x000020E0 File Offset: 0x000002E0
		private static void Main(string[] args)
		{
			Console.WriteLine("Enter the flag : ");
			string input = Console.ReadLine() ?? "";
			bool flag = input.Length != 42;
			if (flag)
			{
				Console.WriteLine("Wrong length!");
			}
			else
			{
				bool flag2 = !input.StartsWith("Securinets{") || !input.EndsWith("}");
				if (flag2)
				{
					Console.WriteLine("Invalid flag format!");
				}
				else
				{
					int start = input.IndexOf('{') + 1;
					string part = input.Substring(start, 7);
					bool flag3 = Program.Rot13(part) != "Wh5g_4_";
					if (flag3)
					{
						Console.WriteLine("Wrong flag!");
					}
					else
					{
						string part2 = input.Substring(start + 7, 4);
						int num;
						bool flag4 = !int.TryParse(part2, out num) || num != 1337;
						if (flag4)
						{
							Console.WriteLine("Wrong flag!");
						}
						else
						{
							string part3 = input.Substring(start + 12, 18);
							byte[] enc = new byte[]
							{
								75,
								144,
								90,
								165,
								145,
								140,
								59,
								34,
								8,
								230,
								139,
								99,
								179,
								59,
								104,
								168,
								114,
								124
							};
							bool flag5 = part3.Length != enc.Length;
							if (flag5)
							{
								Console.WriteLine("Wrong flag!");
							}
							else
							{
								for (int i = 0; i < part3.Length; i++)
								{
									int t = (int)((byte)part3[i] ^ 120);
									t = (t + (i << 2 & 255) & 255);
									t = (t * 5 & 255);
									bool flag6 = t != (int)enc[i];
									if (flag6)
									{
										Console.WriteLine("Wrong flag!");
										return;
									}
								}
								Console.WriteLine("Correct flag!");
							}
						}
					}
				}
			}
		}
	}
}
```

- First, the program asks for the flag, it checks if the flag length is 42.
- Second, it checks if it starts with **Securinets{** and ends with **}**.
- Third, It searchs the index of **{** and takes 7 characters as the first part and encodes it with rot13 and checks if it is equal to **Wh5g_4_**.
- Fourth, it takes the 2nd part which is 4 characters, checks if it is a number and must equal to **1337**.
- For the third part, each character undergoes this transformation:
```c#
int t = (int)((byte)part3[i] ^ 120);     
t = (t + (i << 2) & 255) & 255;         
t = (t * 5) & 255;                      
```

This result is compared against the encrypted array:
```
[75, 144, 90, 165, 145, 140, 59, 34, 8, 230, 139, 99, 179, 59, 104, 168, 114, 124]
```
Now we can write our python solver:
```py
XOR_CONST = 0x78
MUL = 5
MUL_INV = 205  

enc = bytes([
    0x4B, 0x90, 0x5A, 0xA5, 0x91, 0x8C, 0x3B, 0x22, 0x08,
    0xE6, 0x8B, 0x63, 0xB3, 0x3B, 0x68, 0xA8, 0x72, 0x7C
])

def rot13(s: str) -> str:
    out = []
    for c in s:
        if 'a' <= c <= 'z':
            out.append(chr((ord(c)-97+13) % 26 + 97))
        elif 'A' <= c <= 'Z':
            out.append(chr((ord(c)-65+13) % 26 + 65))
        else:
            out.append(c)
    return ''.join(out)

part1 = rot13("Wh5g_4_")  

part2 = "1337"

part3_bytes = []
for i, e in enumerate(enc):
    t = (e * MUL_INV) & 0xFF              
    t = (t - ((i << 2) & 0xFF)) & 0xFF    
    b = t ^ XOR_CONST                     
    part3_bytes.append(b)

part3 = bytes(part3_bytes).decode('ascii')

flag = f"Securinets{{{part1}{part2}_{part3}}}"
print(flag)
```

Running our solver will give us the flag.

    Securinets{Ju5t_4_1337_w4rmup_f0r_c_sh4rp}

***Author: OTC***