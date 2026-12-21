#include <stdlib.h>
#include <stdio.h>

int getFileLines(FILE *fp) {
    int c, count = 0;
    int lastCharacter = '\n';

    if (fp == NULL)
        return 0;

    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n')
            ++count;

        lastCharacter = c;
    }

    if (lastCharacter != '\n')
        ++count;

    fseek(fp, 0, SEEK_SET);

    return count;
}

int getCurrLineSize(FILE *fp) {
    int c, count = 0;

    for (;;) {
        c = fgetc(fp);

        if (c == EOF || c == '\n')
            break;

        ++count;
    }

    return count;
}

char** getStringsFromFile(FILE *fp, int lines) {
    char **s = malloc(lines * sizeof(char*));

    for (int i = 0; i < lines; i++) {
        long position = ftell(fp);
        int j, c, size = getCurrLineSize(fp);
        fseek(fp, position, SEEK_SET);

        char *line = malloc((size + 1) * sizeof(char));
    
        for (j = 0; (c = fgetc(fp)) != EOF; j++) {
            if (c == '\n')
                break;

            line[j] = c;
        }

        line[j] = '\0';
        s[i] = line;
    }

    return s;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        puts("File path not indicated");
        return EXIT_FAILURE;
    }

    char *fname = argv[1];
    FILE *fp = fopen(fname, "r");

    if (!fp) {
        perror("File opening failed");
        return EXIT_FAILURE;
    }

    int lines = getFileLines(fp);
    char **s = getStringsFromFile(fp, lines);

    if (lines > 0 && s == NULL) {
        puts("Memory allocation failed");
        fclose(fp);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < lines; i++)
        puts(s[i]);

    if (ferror(fp))
        puts("I/O error when reading");
    else if (feof(fp))
        puts("End of file is reached successfully");

    for (int i = 0; i < lines; i++)
        free(s[i]);

    free(s);
    fclose(fp);

    return EXIT_SUCCESS;
}
