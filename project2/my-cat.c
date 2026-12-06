/*
 * my-cat.c - CT30A3370 harjoitustyo, Project 2: Unix Utilities
 * Tekija: Vili Liuksiala
 *
 * Tulostaa annetut tiedostot jarjestyksessa stdoutiin.
 * Ilman tiedostoja ohjelma lopettaa paluuarvolla 0. Jos tiedostoa ei voi avata,
 * tulostetaan "my-cat: cannot open file" ja lopetetaan paluuarvolla 1.
 *
 * Kaannos: gcc -o my-cat my-cat.c -Wall -Werror
 * Lahde: OSTEP-projektin tehtavananto (initial-utilities/wcat), man fopen(3), fgets(3).
 */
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
