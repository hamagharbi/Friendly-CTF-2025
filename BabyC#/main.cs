using System;

namespace REV
{
    class Program
    {
        static string Rot13(string input)
        {
            char[] array = input.ToCharArray();
            for (int i = 0; i < array.Length; i++)
            {
                char c = array[i];
                if (c >= 'a' && c <= 'z')
                {
                    c = (char)((c - 'a' + 13) % 26 + 'a');
                }
                else if (c >= 'A' && c <= 'Z')
                {
                    c = (char)((c - 'A' + 13) % 26 + 'A');
                }
                array[i] = c;
            }
            return new string(array);
        }

        static void Main(string[] args)
        {
            Console.WriteLine("Enter the flag : ");
            string input = Console.ReadLine() ?? "";

            if (input.Length != 42)
            {
                Console.WriteLine("Wrong length!");
                return;
            }

            if (!input.StartsWith("Securinets{") || !input.EndsWith("}"))
            {
                Console.WriteLine("Invalid flag format!");
                return;
            }

            int start = input.IndexOf('{') + 1;

            string part1 = input.Substring(start, 7);
            if (Rot13(part1) != "Wh5g_4_")
            {
                Console.WriteLine("Wrong flag!");
                return;
            }

            string part2 = input.Substring(start + 7, 4);
            if (!int.TryParse(part2, out int num) || num != 1337)
            {
                Console.WriteLine("Wrong flag!");
                return;
            }

            string part3 = input.Substring(start + 12, 18);

            byte[] enc = {
                0x4B, 0x90, 0x5A, 0xA5, 0x91, 0x8C, 0x3B, 0x22, 0x08,
                0xE6, 0x8B, 0x63, 0xB3, 0x3B, 0x68, 0xA8, 0x72, 0x7C
            };

            if (part3.Length != enc.Length)
            {
                Console.WriteLine("Wrong flag!");
                return;
            }

            for (int i = 0; i < part3.Length; i++)
            {
                int t = (byte)part3[i] ^ 0x78;
                t = (t + ((i << 2) & 0xFF)) & 0xFF;
                t = (t * 5) & 0xFF;

                if (t != enc[i])
                {
                    Console.WriteLine("Wrong flag!");
                    return;
                }
            }

            Console.WriteLine("Correct flag!");
        }
    }
}