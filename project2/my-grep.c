/*
 * my-grep.c - CT30A3370 harjoitustyo, Project 2: Unix Utilities
 * Tekija: Vili Liuksiala
 *
 * Tulostaa rivit, joilla hakusana esiintyy (kirjainkoko merkitsee).
 *   ./my-grep hakusana [tiedosto ...]
 * Ilman tiedostoja luetaan stdinia. Rivin pituutta ei rajoiteta, koska rivit
 * luetaan getline()-funktiolla. Tyhja hakusana tasmaa kaikkiin riveihin.
 *
 * Kaannos: gcc -o my-grep my-grep.c -Wall -Werror
 * Lahde: OSTEP-projektin tehtavananto (initial-utilities/wgrep), man getline(3), strstr(3).
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Kay virran lapi rivi kerrallaan ja tulostaa hakusanan sisaltavat rivit */
static void grep_stream(const char *term, FILE *fp) {
    char *line = NULL;
    size_t cap = 0;
    while (getline(&line, &cap, fp) != -1) {
        if (strstr(line, term) != NULL)
            printf("%s", line);
    }
    free(line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }
    const char *term = argv[1];

    if (argc == 2) {                 /* ei tiedostoja: luetaan stdinia */
        grep_stream(term, stdin);
        return 0;
    }
    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }
        grep_stream(term, fp);
        fclose(fp);
    }
    return 0;
}
