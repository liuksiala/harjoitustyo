/* Lahde: OSTEP-projektit (github.com/remzi-arpacidusseau/ostep-projects), Linuxin man-sivut */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* Kirjoittaa yhden jakson: 4 tavun pituus + merkki */
static void write_run(int32_t count, char c) {
    fwrite(&count, sizeof(int32_t), 1, stdout);
    fwrite(&c, sizeof(char), 1, stdout);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int32_t count = 0;   /* nykyisen jakson pituus */
    int prev = EOF;      /* nykyisen jakson merkki */

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-zip: cannot open file\n");
            exit(1);
        }
        int c;
        while ((c = fgetc(fp)) != EOF) {
            if (c == prev) {
                count++;
            } else {
                if (count > 0)
                    write_run(count, (char)prev);
                prev = c;
                count = 1;
            }
        }
        fclose(fp);
    }
    if (count > 0)          /* viimeinen jakso */
        write_run(count, (char)prev);
    return 0;
}
