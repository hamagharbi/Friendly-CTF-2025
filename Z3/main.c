#include <stdio.h>
#include <string.h>

int main() {
    char s[40];
    printf("Enter the flag: ");
    scanf("%39s", s);

    int len = (int)strlen(s);
    if (len != 39) {
        printf("Wrong length! Try again.\n");
        return 0;
    }

    if (

        ( (int)s[37] >= 0x33 && (int)s[37] <= 0x33 ) && 
        ( (int)s[5]  >  104   && (int)s[5] < 106 ) &&   
        ( (int)s[28] == 0x72 ) &&                          
        ( (int)s[16] == 117 && (int)s[16] != 0x74 ) &&  
        ( (int)s[9]  == 0x73 ) &&                       
        ( (int)s[26] == 0x65 ) &&                          
        ( (int)s[38] == 0x7D ) &&                       
        ( ((int)s[12] + 0x30) == 0x60 ) &&              
        ( (int)s[20] == 0x5F ) &&                       
        ( ((int)s[14] * 2 - 0x33) == 51 ) &&            
        ( (int)s[32] == 0x66 ) &&                       
        ( (int)s[1]  == 0x65 ) &&                       
        ( (int)s[31] == 0x5F ) &&                       
        ( (int)s[8]  == 0x74 ) &&                       
        ( ((int)s[10] ^ (int)s[24]) == (0x7B ^ 0x5F) ) && 
        ( (int)s[25] == 0x73 && (int)s[25] != 114 ) &&  
        ( (int)s[13] >= 0x70 && (int)s[13] <= 0x70 ) && 
        ( (int)s[6]  == 0x6E ) &&                       
        ( (int)s[36] == 0x7A ) &&                       
        ( (int)s[22] / 1 == 0x30 ) &&                   
        ( (int)s[4]  == 0x72 ) &&                       
        ( (int)s[19] == 0x79 ) &&                       
        ( (int)s[33] == 0x30 ) &&                         
        ( (int)s[15] > 101 && (int)s[15] < 103 ) &&     
        ( (int)s[18] == 0x6C ) &&                       
        ( (int)s[35] == 0x5F ) &&                       
        ( (int)s[2]  == 0x63 ) &&                       
        ( (int)s[29] > 98 && (int)s[29] <= 99 ) &&      
        ( (int)s[21] == 121   && (int)s[21] != 0x74 ) && 
        ( ((int)s[11] - (int)s[12]) == (0x68 - 0x30) ) && 
        ( (int)s[0]  == 0x53 ) &&                       
        ( (int)s[7]  >= 101   && (int)s[7] <= 0x65 ) && 
        ( (int)s[30] == 0x68 ) &&                       
        ( (int)s[24] == 0x5F ) &&                       
        ( ((int)s[27] ^ 0x64) == 0x50 ) &&              
        ( (int)s[17] == 0x6C ) &&                       
        ( (int)s[3]  == 0x75 ) &&                       
        ( (int)s[34] == 0x72 ) &&                       
        ( (int)s[23] >= 117 && (int)s[23] <= 117 ) &&   
        ( (int)s[10] == 0x7B ) &&                       
        ( ((int)s[0] + (int)s[38]) == (0x53 + 0x7D) )   
    ) {
        printf("Sa77it! Wassel!\n");
    } else {
        printf("N444h!\n");
    }
    return 0;
}