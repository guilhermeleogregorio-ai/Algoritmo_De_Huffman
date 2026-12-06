#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

void destruir_arvore(t_huffman_tree *no) {
    if (no == NULL) {
        return;
    }
    destruir_arvore(no->esquerda);
    destruir_arvore(no->direita);
    free(no);
}

void limpar_codigos(t_huffman *huffman) {
    for (int i = 0; i < TAM_ALFABETO; i++) {
        huffman->codigos[i][0] = '\0';
    }
}

void zerar_huffman(t_huffman *huffman) {
    for (int i = 0; i < TAM_ALFABETO; i++) {
        huffman->frequencias[i] = 0;
    }
    limpar_codigos(huffman);
    destruir_arvore(huffman->raiz);
    huffman->raiz = NULL;
}

void iniciar_huffman(t_huffman *huffman) {
    huffman->raiz = NULL;
    zerar_huffman(huffman);
}

void adicionar_frequencia(t_huffman *huffman, char simbolo, int frequencia) {
    huffman->frequencias[(unsigned char)simbolo] = frequencia;
}
