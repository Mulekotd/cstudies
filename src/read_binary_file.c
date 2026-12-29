#include <stdio.h>
#include <stdlib.h>
#include "algorithms/heapsort.h"

// Obtém o tamanho de um arquivo binário
long getFileSize(FILE *fp) {
    fseek(fp, 0L, SEEK_END);
    return ftell(fp);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        puts("Quantidade de parâmetros inválida");
        return EXIT_FAILURE;
    }

    // Parâmetros
    char *fileName = argv[1];

    // Abre arquivo
    FILE *fp = fopen(fileName, "rb");

    if (fp == NULL) {
        perror("Não foi possível abrir o arquivo indicado");
        return EXIT_FAILURE;
    }

    // Identifica o tamanho total do arquivo
    long fileSize = getFileSize(fp);
    int n = fileSize / sizeof(int);

    if (n <= 0) {
        puts("Arquivo vazio");
        return EXIT_FAILURE;
    }

    // Aloca um vetor com tamanho sufuciente
    int *buffer = malloc(n * sizeof(int));

    if (buffer == NULL) {
        puts("Não foi possível alocar memória");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Lê o arquivo binário  
    rewind(fp); // Retorna o ponteiro para o início do arquivo
    fread(buffer, sizeof(int), n, fp); 

    puts("=== Antes de Ordenar ===");
    for (int i = 0; i < n; i++)
        printf("Buffer[%d] : %d\n", i, buffer[i]);

    // Ordena o buffer
    heapsort(buffer, n, HEAP_MAX);

    puts("\n=== Depois de Ordenar ===");
    for (int i = 0; i < n; i++)
        printf("Buffer[%d] : %d\n", i, buffer[i]);

    // Libera memória
    free(buffer);
    fclose(fp);

    return EXIT_SUCCESS;
}
