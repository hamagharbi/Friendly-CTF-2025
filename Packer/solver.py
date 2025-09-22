from z3 import *

k = [Int(f'k{i}') for i in range(16)]
s = Solver()

for i in range(16):
    s.add(And(k[i] >= 0x20, k[i] <= 0x7E))

s.add(k[0] + k[1] == 165)   
s.add(k[0] - k[1] == 5)     
s.add(k[2] + k[3] == 183)   
s.add(k[2] - k[3] == -7)    

for i in range(4, 8):
    s.add(And(k[i] >= ord('0'), k[i] <= ord('9')))

s.add(k[4] + k[5] + k[6] + k[7] == 201)                 
s.add(1*k[4] + 2*k[5] + 3*k[6] + 4*k[7] == 508)

num_4 = (k[4]-ord('0'))*1000 + (k[5]-ord('0'))*100 + (k[6]-ord('0'))*10 + (k[7]-ord('0'))
s.add(num_4 == 2025)

s.add(k[8]  == 95)
s.add(k[11] == 95)

s.add(k[9] + k[10] == 141)  
s.add(k[9] - k[10] == 39)   

s.add(k[12] + k[13] == 158) 
s.add(k[12] - k[13] == 52)  

s.add(k[14] + k[15] == 66)  
s.add(k[14] == k[15])

sum_all = Sum(k)
t = Int('t')
s.add(sum_all == 256*t + 0x50)

if s.check() != sat:
    print("UNSAT")
else:
    m = s.model()
    key_bytes = bytes(m[x].as_long() for x in k)
    print("Key :", key_bytes.decode('ascii'))