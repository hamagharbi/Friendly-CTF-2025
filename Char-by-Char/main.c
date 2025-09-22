#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void setup(){
	setbuf(stdout,0);
	setbuf(stdin,0);
	setbuf(stderr,0);
	return;
}

int main(void) {
    setup();
    FILE *f = fopen("flag.txt", "r");
    if (!f) { perror("flag.txt"); return EXIT_FAILURE; }

    char flag[128];
    if (!fgets(flag, sizeof flag, f)) { perror("read flag"); fclose(f); return EXIT_FAILURE; }
    fclose(f);
    flag[strcspn(flag, "\r\n")] = 0;          

    size_t n = strlen(flag);
    for (size_t i = 0; i < n; i++) {
        printf("> ");
        fflush(stdout);

        int c = getchar();                  
        if (c == '\r') c = getchar();         
        if (c == '\n') {                      
            printf("Incorrect :(\n");
            return EXIT_FAILURE;
        }

        int d;
        while ((d = getchar()) != '\n' && d != EOF) {}

        if ((unsigned char)c == (unsigned char)flag[i]) {
            printf("Correct!\n");
        } else {
            printf("Incorrect :(\n");
            return EXIT_FAILURE;
        }
    }
    return 0;
}
