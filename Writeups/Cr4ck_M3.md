# Cr4ck_M3 Writeup
**Description :**
It seems solid, but every wall has cracks — and this one is basically see-through.

**Attachment :**
[main](../Cr4ck_M3/Cr4ck_M3.exe)

We start by running the command `file` to know the type of our file:

    Cr4ck_M3.exe: PE32 executable (GUI) Intel 80386 (stripped to external PDB), for MS Windows, 9 sections

It appears to be a Windows PE executable, but let's investigate further.

This program is actually a **Java executable wrapped by Launch4j**. Launch4j is a cross-platform tool for wrapping Java applications distributed as JAR files in lightweight Windows native executables.

- The description mentions "basically see-through" - hinting at transparency/easy extraction.
- Despite being a `.exe`, it's actually a Java application underneath.

Since Launch4j simply wraps JAR files, **we can unzip the .exe file directly** to extract the original Java application:

```bash
unzip Cr4ck_M3.exe
```

After unzipping the program, we find the **Java class files** of the original application:

```bash
$ ls
META-INF  'Main$1.class'   Main.class
```

The extraction reveals:
- `META-INF/` - Contains the JAR manifest file
- `Main.class` - The main application class
- `Main$1.class` - An inner class (anonymous or nested class within Main)

We open the `main` class to see the source code:

```java
//
// Source code recreated from a .class file by IntelliJ IDEA
// (powered by FernFlower decompiler)
//

import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Component;
import java.awt.GridLayout;
import java.awt.event.ActionEvent;
import javax.swing.AbstractAction;
import javax.swing.JButton;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.JTextField;
import javax.swing.SwingUtilities;
import javax.swing.border.EmptyBorder;

public class Main extends JFrame {
    private final JTextField in = new JTextField(48);
    private final JLabel msg = new JLabel("hint: Securinets{...}");
    private static final int[] _A = new int[]{32, 91, 66, 81, 75, 115, 81, 109, 93, 105, 82, 164, 165, 114, 150, 134, 118, 146, 119, 141, 88};
    private static final int[] _B = new int[]{191, 89, 171, 147, 140, 117, 247, 101, 117, 108, 135, 237, 183, 251};
    private static final int[] _C = new int[]{163, 157, 80, 84, 84, 141, 236, 189, 208, 240, 150, 98, 209, 102, 72};

    public Main() {
        super("Cr4ck_M3");
        this.setDefaultCloseOperation(3);
        JPanel root = new JPanel(new BorderLayout(8, 8));
        root.setBorder(new EmptyBorder(12, 12, 12, 12));
        JPanel north = new JPanel(new GridLayout(0, 1, 6, 6));
        north.add(new JLabel("Enter the flag :"));
        north.add(this.in);
        JButton check = new JButton(new AbstractAction("CHECK") {
            public void actionPerformed(ActionEvent e) {
                boolean ok = Main.verify(Main.this.in.getText());
                Main.this.msg.setText(ok ? "✅ Correct!" : "❌ Nope.");
                Main.this.msg.setForeground(ok ? new Color(0, 128, 0) : Color.RED);
            }
        });
        root.add(north, "North");
        root.add(check, "Center");
        root.add(this.msg, "South");
        this.setContentPane(root);
        this.pack();
        this.setLocationRelativeTo((Component)null);
    }

    private static int[] tA(String s) {
        byte[] k = "J4V4".getBytes();
        int[] out = new int[s.length()];

        for(int i = 0; i < s.length(); ++i) {
            int ch = s.charAt(i) & 255;
            int v = (ch ^ k[i % k.length] & 255) + i * 3 + 7;
            out[i] = v & 255;
        }

        return out;
    }

    private static int[] tB(String s) {
        int[] S = new int[]{0, 14, 4, 13, 7, 10, 1, 5, 2, 15, 11, 8, 3, 9, 12, 6};
        byte[] RK = "SbxK".getBytes();
        int[] out = new int[s.length()];

        for(int i = 0; i < s.length(); ++i) {
            int v = s.charAt(i) & 255 ^ RK[i % RK.length] & 255;
            v = (v & 240 | S[v & 15]) & 255;
            v = (v << 4 | v >>> 4) & 255;
            v = v + i * 7 + 13 & 255;
            out[i] = v;
        }

        return out;
    }

    private static int[] tC(String s) {
        int[] m = new int[]{2, 3, 5, 7, 11, 13, 17};
        int[] out = new int[s.length()];

        for(int i = 0; i < s.length(); ++i) {
            int ch = s.charAt(i) & 255;
            int v = (ch ^ m[i % m.length]) + 17 & 255;
            v = ror8(v, i % 7 + 1);
            out[i] = v & 255;
        }

        return out;
    }

    private static int ror8(int v, int r) {
        r &= 7;
        return ((v & 255) >>> r | v << 8 - r) & 255;
    }

    private static boolean eq(int[] a, int[] b) {
        if (a != null && b != null && a.length == b.length) {
            int acc = 0;

            for(int i = 0; i < a.length; ++i) {
                acc |= a[i] ^ b[i];
            }

            return acc == 0;
        } else {
            return false;
        }
    }

    private static boolean verify(String s) {
        if (s != null && s.startsWith("Securinets{") && s.endsWith("}")) {
            String pA = s.substring(0, 21);
            String pB = s.substring(21, 35);
            String pC = s.substring(35);
            if (pA.length() == _A.length && pB.length() == _B.length && pC.length() == _C.length) {
                return eq(tA(pA), _A) && eq(tB(pB), _B) && eq(tC(pC), _C);
            } else {
                return false;
            }
        } else {
            return false;
        }
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> (new Main()).setVisible(true));
    }
}
```


This is a **Java Swing GUI application** that implements a flag verification system with custom encryption algorithms.

### Program Structure

1. **GUI Components:**
   - Text input field for entering the flag
   - "CHECK" button to validate the input
   - Status label showing success/failure messages
   - Hint: "Securinets{...}" indicating the flag format

2. **Flag Validation Process:**
   The `verify()` method performs these checks:
   - Flag must start with "Securinets{" and end with "}"
   - Flag is split into **three parts** of specific lengths:
     - **Part A**: Characters 0-20 (21 characters) - "Securinets{xxxxxxxx"
     - **Part B**: Characters 21-34 (14 characters) - middle section
     - **Part C**: Characters 35+ (15 characters) - "xxxxxxx}" (including closing brace)

3. **Three Different Encryption Algorithms:**

   **Algorithm A (`tA`):**
   ```java
   // Uses XOR with key "J4V4", adds position*3+7, masks to byte
   int v = (ch ^ k[i % k.length] & 255) + i * 3 + 7;
   out[i] = v & 255;
   ```

   **Algorithm B (`tB`):**
   ```java
   int v = s.charAt(i) & 255 ^ RK[i % RK.length] & 255;
   v = (v & 240 | S[v & 15]) & 255;         
   v = (v << 4 | v >>> 4) & 255;             
   v = v + i * 7 + 13 & 255;                 
   ```

   **Algorithm C (`tC`):**
   ```java
   int v = (ch ^ m[i % m.length]) + 17 & 255;  
   v = ror8(v, i % 7 + 1);                     
   ```

### Expected Encrypted Values

The program compares encrypted parts against these arrays:
- `_A = {32, 91, 66, 81, 75, 115, 81, 109, 93, 105, 82, 164, 165, 114, 150, 134, 118, 146, 119, 141, 88}`
- `_B = {191, 89, 171, 147, 140, 117, 247, 101, 117, 108, 135, 237, 183, 251}`  
- `_C = {163, 157, 80, 84, 84, 141, 236, 189, 208, 240, 150, 98, 209, 102, 72}`


To solve this, we need to **reverse each encryption algorithm** and decrypt the expected values:

1. **Reverse Algorithm A** to get the first 21 characters
2. **Reverse Algorithm B** to get the middle 14 characters  
3. **Reverse Algorithm C** to get the last 15 characters
4. **Concatenate** all parts to form the complete flag

We can now write our pyhton solver:
```py
def rol8(v, r):
    r &= 7
    return ((v << r) | ((v & 0xFF) >> (8 - r))) & 0xFF

def ror8(v, r):
    r &= 7
    return (((v & 0xFF) >> r) | (v << (8 - r))) & 0xFF

A_REF = [32, 91, 66, 81, 75, 115, 81, 109, 93, 105, 82, 164, 165, 114, 150, 134, 118, 146, 119, 141, 88]
B_REF = [191, 89, 171, 147, 140, 117, 247, 101, 117, 108, 135, 237, 183, 251]
C_REF = [163, 157, 80, 84, 84, 141, 236, 189, 208, 240, 150, 98, 209, 102, 72]

def invA(arr):
    key = b"J4V4"
    out = []
    for i, v in enumerate(arr):

        v = (v - (i*3 + 7)) & 0xFF

        ch = v ^ key[i % len(key)]
        out.append(ch)
    return bytes(out).decode('latin1')

def invB(arr):
    S = [0x0,0xE,0x4,0xD,0x7,0xA,0x1,0x5,0x2,0xF,0xB,0x8,0x3,0x9,0xC,0x6]

    invS = [0]*16
    for i, s in enumerate(S):
        invS[s] = i
    key = b"SbxK"

    out = []
    for i, v in enumerate(arr):

        v = (v - (i*7 + 13)) & 0xFF

        v = ((v << 4) | (v >> 4)) & 0xFF

        hi = (v & 0xF0)
        lo = v & 0x0F
        v = hi | invS[lo]

        ch = v ^ key[i % len(key)]
        out.append(ch & 0xFF)
    return bytes(out).decode('latin1')

def invC(arr):
    mask = [2,3,5,7,11,13,17]
    out = []
    for i, v in enumerate(arr):

        v = rol8(v, (i % 7) + 1)

        v = (v - 17) & 0xFF

        ch = v ^ mask[i % len(mask)]
        out.append(ch & 0xFF)
    return bytes(out).decode('latin1')

partA = invA(A_REF)                   
partB = invB(B_REF)                   
partC = invC(C_REF)                   

flag = partA + partB + partC
print("Part A:", partA)
print("Part B:", partB)
print("Part C:", partC)
print("Flag  :", flag)
```

Running our solver it will output the flag:

    Securinets{H0p3fully_y0u_l0v3_j4v4_4ft3r_th1s_0n3}

***Author: OTC***