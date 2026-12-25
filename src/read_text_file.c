#include <stdlib.h>
#include <stdio.h>

int countFileLines(FILE *fp) {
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

int countCurrentLineCharacters(FILE *fp) {
    int c, count = 0;

    for (;;) {
        c = fgetc(fp);

        if (c == EOF || c == '\n')
            break;

        ++count;
    }

    return count;
}

char **readFileLines(FILE *fp, int lineCount) {
    char **lines = malloc(lineCount * sizeof(char *));

    for (int i = 0; i < lineCount; i++) {
        long position = ftell(fp);
        int c, j;
        int lineLength = countCurrentLineCharacters(fp);

        fseek(fp, position, SEEK_SET);

        char *str = malloc((lineLength + 1) * sizeof(char));

        for (j = 0; (c = fgetc(fp)) != EOF; j++) {
            if (c == '\n')
                break;

            str[j] = c;
        }

        str[j] = '\0';
        lines[i] = str;
    }

    return lines;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        puts("Caminho do arquivo não foi indicado");
        return EXIT_FAILURE;
    }

    // Parâmetros
    char *fileName = argv[1];

    // Abre arquivo
    FILE *fp = fopen(fileName, "r");

    if (!fp) {
        perror("Falha na abertura do arquivo");
        return EXIT_FAILURE;
    }

    int lineCount = countFileLines(fp);
    char **lines = readFileLines(fp, lineCount);

    if (lineCount > 0 && lines == NULL) {
        puts("Falha na alocação de memória");
        fclose(fp);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < lineCount; i++)
        puts(lines[i]);

    if (ferror(fp))
        puts("Ocorreu um erro de E/S durante a leitura do arquivo");
    else if (feof(fp))
        puts("Fim do arquivo alcançado com sucesso");

    for (int i = 0; i < lineCount; i++)
        free(lines[i]);

    // Libera memória 
    free(lines);
    fclose(fp);

    return EXIT_SUCCESS;
}
