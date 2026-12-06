/* Lahde: OSTEP-projektit (github.com/remzi-arpacidusseau/ostep-projects), Linuxin man-sivut */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }
        int32_t count;
        char c;
        /* luetaan tietue kerrallaan: ensin pituus, sitten merkki */
        while (fread(&count, sizeof(int32_t), 1, fp) == 1) {
            if (fread(&c, sizeof(char), 1, fp) != 1) {
                fprintf(stderr, "my-unzip: corrupted file\n");
                exit(1);
            }
            for (int32_t k = 0; k < count; k++)
                putchar(c);
        }
        fclose(fp);
    }
    return 0;
}
