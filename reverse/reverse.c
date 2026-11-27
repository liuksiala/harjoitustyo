/*
 * reverse.c - CT30A3370 harjoitustyo, Project 1: Warmup to C and Unix programming
 * Tekija: Vili Liuksiala
 *
 * Lukee rivit syotteesta ja tulostaa ne kaanteisessa jarjestyksessa.
 *   ./reverse                      stdin  -> stdout
 *   ./reverse input.txt            tiedosto -> stdout
 *   ./reverse input.txt output.txt tiedosto -> tiedosto
 *
 * Rivien ja tiedoston pituutta ei rajoiteta: rivit luetaan getline()-funktiolla,
 * joka varaa puskurin dynaamisesti, ja rivit tallennetaan linkitettyyn listaan.
 * Lista rakennetaan lisaamalla uusi rivi aina listan alkuun (pino), jolloin
 * listan lapikaynti alusta loppuun tulostaa rivit valmiiksi kaanteisessa jarjestyksessa.
 *
 * Kaannos: gcc -Wall -Werror -o reverse reverse.c
 *
 * Lahteet: OSTEP-projektin tehtavananto (github.com/remzi-arpacidusseau/ostep-projects,
 * initial-reverse) seka man-sivut getline(3), fopen(3), stat(2).
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* Linkitetyn listan solmu: yksi syotteen rivi */
typedef struct node {
    char *line;
    struct node *next;
} node_t;

/* Tulostaa virheilmoituksen stderriin ja lopettaa paluuarvolla 1 */
static void fail(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

/* Avaa tiedoston; epaonnistuessa tehtavanannon mukainen virheilmoitus */
static FILE *open_file(const char *name, const char *mode) {
    FILE *fp = fopen(name, mode);
    if (fp == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", name);
        exit(1);
    }
    return fp;
}

/* Lukee kaikki rivit virrasta ja palauttaa listan, jonka ensimmainen alkio on viimeinen rivi */
static node_t *read_lines(FILE *in) {
    node_t *head = NULL;
    char *line = NULL;
    size_t cap = 0;
    ssize_t len;

    while ((len = getline(&line, &cap, in)) != -1) {
        node_t *n = malloc(sizeof(node_t));
        if (n == NULL)
            fail("malloc failed");
        /* getline kayttaa samaa puskuria uudelleen, joten rivi kopioidaan */
        n->line = malloc(len + 1);
        if (n->line == NULL)
            fail("malloc failed");
        memcpy(n->line, line, len + 1);
        n->next = head;          /* uusi rivi listan alkuun */
        head = n;
    }
    free(line);
    return head;
}

/* Tulostaa listan rivit. Jos viimeiselta rivilta puuttuu rivinvaihto,
   se lisataan, jotta kaanteisessa tulosteessa rivit eivat liimaudu yhteen. */
static void write_lines(node_t *head, FILE *out) {
    for (node_t *n = head; n != NULL; n = n->next) {
        size_t len = strlen(n->line);
        fputs(n->line, out);
        if (len == 0 || n->line[len - 1] != '\n')
            fputc('\n', out);
    }
}

static void free_lines(node_t *head) {
    while (head != NULL) {
        node_t *next = head->next;
        free(head->line);
        free(head);
        head = next;
    }
}

int main(int argc, char *argv[]) {
    FILE *in = stdin;
    FILE *out = stdout;

    if (argc > 3)
        fail("usage: reverse <input> <output>");

    if (argc >= 2)
        in = open_file(argv[1], "r");

    if (argc == 3) {
        /* Sama tiedosto voi olla eri nimella (esim. kova linkki tai ./a.txt vs a.txt),
           joten verrataan laitetta ja i-solmua eika pelkkaa nimea. */
        struct stat s_in, s_out;
        if (strcmp(argv[1], argv[2]) == 0)
            fail("Input and output file must differ");
        if (stat(argv[1], &s_in) == 0 && stat(argv[2], &s_out) == 0 &&
            s_in.st_dev == s_out.st_dev && s_in.st_ino == s_out.st_ino)
            fail("Input and output file must differ");
        out = open_file(argv[2], "w");
    }

    node_t *lines = read_lines(in);
    write_lines(lines, out);
    free_lines(lines);

    if (in != stdin)
        fclose(in);
    if (out != stdout && fclose(out) != 0) {
        perror("fclose");
        return 1;
    }
    return 0;
}
