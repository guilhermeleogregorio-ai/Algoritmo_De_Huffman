// Trabalho Pratico 06 - Algoritmo de Huffman
#include <stdio.h>
#include <string.h>
#include "huffman.h"

#define TAM_LINHA 10000
#define TAM_COMANDO 20

void comando_add(t_huffman *huffman, char *linha) {
    char simbolo;
    int frequencia;

    if (sscanf(linha, "%*s %c %d", &simbolo, &frequencia) == 2 && frequencia > 0) {
        adicionar_frequencia(huffman, simbolo, frequencia);
    }
}

void comando_cod(t_huffman *huffman, char *linha) {
    char texto[TAM_LINHA] = "";

    sscanf(linha, "%*s %s", texto);
    if (!codificar(huffman, texto)) {
        printf("invalid\n");
    }
}

void comando_dec(t_huffman *huffman, char *linha) {
    char bits[TAM_LINHA] = "";
    char saida[TAM_LINHA] = "";

    if (sscanf(linha, "%*s %s", bits) == 1 && decodificar(huffman, bits, saida)) {
        printf("%s\n", saida);
    } else {
        printf("invalid\n");
    }
}


int executar_comando(t_huffman *huffman, char *comando, char *linha) {
    if (strcmp(comando, "add") == 0) {
        comando_add(huffman, linha);
    } else if (strcmp(comando, "calc") == 0) {
        calcular_codigos(huffman);
    } else if (strcmp(comando, "print") == 0) {
        imprimir_tabela(huffman); 
    }else if (strcmp(comando, "clear") == 0) {
        zerar_huffman(huffman);
    } else if (strcmp(comando, "cod") == 0) {
        comando_cod(huffman, linha);
    } else if (strcmp(comando, "dec") == 0) {
        comando_dec(huffman, linha);
    } else if (strcmp(comando, "exit") == 0) {
        return 0;
    }
    return 1;
}

int main() {
    t_huffman huffman;
    char linha[TAM_LINHA];
    char comando[TAM_COMANDO];
    int continuar = 1;

    iniciar_huffman(&huffman);

    while (continuar && fgets(linha, TAM_LINHA, stdin) != NULL) {
        if (sscanf(linha, "%19s", comando) == 1) {
            continuar = executar_comando(&huffman, comando, linha);
        }
    }

    zerar_huffman(&huffman);
    return 0;
}
