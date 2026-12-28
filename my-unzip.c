#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int unzip_file(FILE *file) {
    uint32_t count;
    unsigned char character;

    while (fread(&count, sizeof(count), 1, file) == 1) {
        if (fread(&character, 1, 1, file) != 1) {
            fprintf(stderr, "my-unzip: invalid compressed file\n");
            return 1;
        }

        for (uint32_t i = 0; i < count; i++) {
            if (putchar(character) == EOF) {
                return 1;
            }
        }
    }

    if (ferror(file)) {
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[]) {

    // Tarkistetaan, että tiedostoargumentti on annettu
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "rb");

        if (file == NULL) {
            fprintf(stderr, "my-unzip: cannot open file\n");
            return 1;
        }

        if (unzip_file(file) != 0) {
            fclose(file);
            return 1;
        }
        fclose(file);
    }
    return 0;
}
