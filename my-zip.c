#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

int write_run(uint32_t count, unsigned char character) {
    if (fwrite(&count, sizeof(count), 1, stdout) != 1) {
        return 1;
    }

    if (fwrite(&character, 1, 1, stdout) != 1) {
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        return 1;
    }

    uint32_t count = 0;
    unsigned char previous = 0;

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "rb");

        if (file == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            return 1;
        }

        int current;

        while ((current = fgetc(file)) != EOF) {
            if (count == 0) {
                previous = (unsigned char)current;
                count = 1;
            }
            else if ((unsigned char)current == previous && count < UINT32_MAX) {
                count++;
            }
            else {
                if (write_run(count, previous) != 0) {
                    fclose(file);
                    return 1;
                }
                previous = (unsigned char)current;
                count = 1;
            }
        }
        fclose(file);
    }
    if (count > 0) {
        if (write_run(count, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
