#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void search_file(FILE *file, const char *searchterm) {
    char *line = NULL;
    size_t length = 0;
    ssize_t nread;

    while ((nread = getline(&line, &length, file)) != -1) {
        if (strstr(line, searchterm) != NULL) {
            fwrite(line, 1, (size_t)nread, stdout);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {

    // Tarkistetaan, että hakusana on annettu
    if (argc < 2) {
        fprintf(stderr, "my-grep: searchterm [file ...]\n");
        return 1;
    }

    const char *searchterm = argv[1];

    // Jos tiedostoja ei anneta, luetaan standard inputista
    if (argc == 2) {
        search_file(stdin, searchterm);
        return 0;
    }

    // Käydään läpi kaikki annetut tiedostot
    for (int i = 2; i < argc; i++) {

        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            fprintf(stderr, "my-grep: cannot open file\n");
            return 1;
        }

        search_file(file, searchterm);
        fclose(file);
    }

    return 0;
}
