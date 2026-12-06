/* Lahde: OSTEP-projektit (github.com/remzi-arpacidusseau/ostep-projects), Linuxin man-sivut */
#include <stdio.h>
#include <stdlib.h>

#define BUFSIZE 4096

int main(int argc, char *argv[]) {
    char buffer[BUFSIZE];

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }
        /* fgets lukee enintaan BUFSIZE-1 merkkia kerrallaan; pidempi rivi
           luetaan useassa osassa, joten rivin pituutta ei tarvitse rajoittaa */
        while (fgets(buffer, BUFSIZE, fp) != NULL)
            printf("%s", buffer);
        fclose(fp);
    }
    return 0;
}
