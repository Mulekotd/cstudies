#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    if (argc != 3) {
        puts("Quantidade de parâmetros indicados inválida");
        return EXIT_FAILURE;
    }

    // Parâmetros
    char *fileName = argv[1]; // Caminho para o arquivo
    int n = atoi(argv[2]); // Quantidade de números lidos

    // Abre arquivo
    FILE *fp = fopen(fileName, "wb");

    if (fp == NULL) {
        perror("Houve um erro ao tentar abrir o arquivo");
        return EXIT_FAILURE;
    }

    int *buffer = malloc(n * sizeof(int));

    if (buffer == NULL) {
        puts("Houve um erro durante a alocação de memória");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Preenche vetor com inteiros lidos
    for (int i = 0; i < n; i++)
        scanf("%d", &buffer[i]);

    // Escreve os números no arquivo
    fwrite(buffer, sizeof(int), n, fp);

    // Libera memória
    free(buffer);
    fclose(fp); // Encerra a stream aberta

    return EXIT_SUCCESS;
}
