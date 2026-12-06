/* Lahde: OSTEP-projektit (github.com/remzi-arpacidusseau/ostep-projects), Linuxin man-sivut */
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
