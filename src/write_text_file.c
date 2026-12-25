#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        puts("Quantidade de argumentos inválida");
        return EXIT_FAILURE;
    }

    // Parâmetros
    char *fileName = argv[1];
    int maxCharacters = atoi(argv[2]);

    // Abre arquivo
    FILE *fp = fopen(fileName, "w");

    if (fp == NULL) {
        perror("Ocorreu um erro ao tentar abrir arquivo");
        return EXIT_FAILURE;
    }

    // Aloca e insere strings em um buffer
    char *buffer = malloc(maxCharacters * sizeof(char));
    fgets(buffer, maxCharacters, stdin);

    // Escreve strings em arquivo de texto
    size_t length = strlen(buffer);
    fwrite(buffer, sizeof(char), length, fp);
    
    // Libera memória
    free(buffer); 
    fclose(fp); // Encerra a stream aberta

    return EXIT_SUCCESS;
}
