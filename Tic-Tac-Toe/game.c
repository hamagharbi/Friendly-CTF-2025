#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<stdint.h>
void buildtable(char value[3][3]);
void win(char value[3][3]);
int randplayer();
int flag = 0;

static int wins_count = 0;
static const int wins_required = 10000; 

static void decrypt_flag_obf(char *dst, size_t dstsz)
{

    volatile unsigned char e[] = {
        99,118,125,92,94,96,92,42,61,37,38,54,97,32,26,26,166,254,254,255,153,228,241,147,159,180,166,243,157,149,180,136,202,163,113,106,44,113,86,29,107,57,124,22,66,36,34,69,248,249,180,185,237
    };

    unsigned int i = 0u;
    unsigned char k = (unsigned char)13; 
    unsigned char *outp = (unsigned char*)dst;
    size_t n = sizeof(e);
    if (dstsz < n + 1) {

        return;
    }
    while (i < n) {
        unsigned char t = (unsigned char)((e[i] - 5u) & 0xFFu);
        unsigned char kk = (unsigned char)(k);

        outp[i] = (unsigned char)(t ^ kk);

        k = (unsigned char)(k + 7u);

        if (((i ^ 0x5Au) & 3u) == 1u) {
            unsigned char junk = (unsigned char)((k << 1) | (k >> 7));
            k ^= (unsigned char)(junk & 0x0Fu);
        }
        if ((i & 7u) == 7u) {
            k = (unsigned char)(k + (unsigned char)(i & 0x3u));
        }
        ++i;
    }
    outp[n] = '\0';

    for (i = 0; i < n; ++i) {
        outp[i] = (unsigned char)((outp[i] ^ (unsigned char)(i * 0u)));
    }
}

static void maybe_reveal_flag(void)
{
    if (wins_count >= wins_required) {
        char buf[128];
        memset(buf, 0, sizeof(buf));
        decrypt_flag_obf(buf, sizeof(buf));
        printf("\nCongratulations! Here is your flag: %s\n", buf);
    }
}
void part1()
{
    system("cls");
    flag = 0; 
    int counter = 0;
    int i = 0;
    int j = 0;
    char player1 = 'X';
    char player2 = 'O';
    char value[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
    buildtable(value);
    while(counter<9)
    {
    if(counter%2 == 0)
    {
        printf("Player 1: ");
        scanf("%d",&i);
        switch(i)
        {
            case 1:if(value[0][0] != 'X' && value[0][0] != 'O'){value[0][0] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 2:if(value[0][1] != 'X' && value[0][1] != 'O'){value[0][1] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 3:if(value[0][2] != 'X' && value[0][2] != 'O'){value[0][2] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 4:if(value[1][0] != 'X' && value[1][0] != 'O'){value[1][0] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 5:if(value[1][1] != 'X' && value[1][1] != 'O'){value[1][1] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 6:if(value[1][2] != 'X' && value[1][2] != 'O'){value[1][2] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 7:if(value[2][0] != 'X' && value[2][0] != 'O'){value[2][0] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 8:if(value[2][1] != 'X' && value[2][1] != 'O'){value[2][1] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 9:if(value[2][2] != 'X' && value[2][2] != 'O'){value[2][2] = player1;break;}
            else{system("cls");buildtable(value);continue;break;}
            default:system("cls");buildtable(value);continue;break;
        }
    }
    else
    {   
        j = randplayer();
        switch(j)
        {
            case 1:if(value[0][0] != 'X' && value[0][0] != 'O'){value[0][0] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 2:if(value[0][1] != 'X' && value[0][1] != 'O'){value[0][1] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 3:if(value[0][2] != 'X' && value[0][2] != 'O'){value[0][2] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 4:if(value[1][0] != 'X' && value[1][0] != 'O'){value[1][0] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 5:if(value[1][1] != 'X' && value[1][1] != 'O'){value[1][1] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 6:if(value[1][2] != 'X' && value[1][2] != 'O'){value[1][2] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 7:if(value[2][0] != 'X' && value[2][0] != 'O'){value[2][0] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 8:if(value[2][1] != 'X' && value[2][1] != 'O'){value[2][1] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            case 9:if(value[2][2] != 'X' && value[2][2] != 'O'){value[2][2] = player2;break;}
            else{system("cls");buildtable(value);continue;break;}
            default:system("cls");buildtable(value);continue;break;
        }
    }
    win(value);
    system("cls");
    buildtable(value);
    if(flag == 1)
    {
        printf("Player 1 wins\n");
        break;
    }
    else if(flag == 2)
    {
        printf("Player 2 wins\n");
        break;
    }
    counter++;
    }
    if(flag == 0)
    {
        printf("Match is draw\n");
    } 
}
void buildtable(char value[3][3])
{
    printf("       |       |       \n");
    printf("   %c   |   %c   |   %c   \n",value[0][0],value[0][1],value[0][2]);
    printf("       |       |       \n");
    printf("------- ------- -------\n");
    printf("       |       |       \n");
    printf("   %c   |   %c   |   %c   \n",value[1][0],value[1][1],value[1][2]);
    printf("       |       |       \n");
    printf("------- ------- -------\n");
    printf("       |       |       \n");
    printf("   %c   |   %c   |   %c   \n",value[2][0],value[2][1],value[2][2]);
    printf("       |       |       \n");
}
void win(char value[3][3])
{

    if(value[0][0]==value[0][1] && value[0][1]==value[0][2])
    {
        if(value[0][0] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[1][0]==value[1][1] && value[1][1]==value[1][2])
    {
        if(value[1][0] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[2][0]==value[2][1] && value[2][1]==value[2][2])
    {
        if(value[2][0] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[0][0]==value[1][0] && value[1][0]==value[2][0])
    {
        if(value[0][0] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[0][1]==value[1][1] && value[1][1]==value[2][1])
    {
        if(value[0][1] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[0][2]==value[1][2] && value[1][2]==value[2][2])
    {
        if(value[0][2] =='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[0][0]==value[1][1]&&value[1][1]==value[2][2])
    {
        if(value[0][0]=='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else if(value[0][2]==value[1][1]&&value[1][1]==value[2][0])
    {
        if(value[0][2]=='X')
        {
            flag = 1;
        }
        else
        {
            flag = 2;
        }
    }
    else
    {
        flag = 0;
    }
}
int randplayer()
{
    int a;
    a = (rand()%9)+1;
    return a;
}
int main()
{
    srand(time(NULL));

    while (1)
    {
        part1();
        if (flag == 1) {
            wins_count++;
        } else {

            if (wins_count > 0) {
                printf("You lost or drew a game. Progress reset.\n");
            }
            wins_count = 0;
        }

        printf("Progress: %d/%d consecutive wins\n", wins_count, wins_required);
        if (wins_count >= wins_required) {
            maybe_reveal_flag();
            break;
        } else {
            int remaining = wins_required - wins_count;
            if (remaining < 0) remaining = 0;
            printf("Note: Win %d more consecutive game(s) to reveal the flag.\n", remaining);
            printf("Press Enter to start the next round...");

            int ch;
            do { ch = getchar(); } while (ch != '\n' && ch != EOF);
            getchar();
        }
    }
    return 0;
}