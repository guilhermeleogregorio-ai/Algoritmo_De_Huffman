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

t_huffman_tree *criar_no(char simbolo, int frequencia) {
    t_huffman_tree *no = malloc(sizeof(t_huffman_tree));
    if (no == NULL) {
        printf("sem memoria\n");
        exit(1);
    }
    no->simbolo = simbolo;
    no->menor = simbolo;
    no->frequencia = frequencia;
    no->esquerda = NULL;
    no->direita = NULL;
    no->proximo = NULL;
    return no;
}

int eh_folha(t_huffman_tree *no) {
    return no->esquerda == NULL && no->direita == NULL;
}

// o no que vem antes tem menor frequencia, e se empatar, o menor caractere
int vem_antes(t_huffman_tree *a, t_huffman_tree *b) {
    if (a->frequencia != b->frequencia) {
        return a->frequencia < b->frequencia;
    }
    return (unsigned char)a->menor < (unsigned char)b->menor;
}

t_huffman_tree *juntar_nos(t_huffman_tree *esquerda, t_huffman_tree *direita) {
    t_huffman_tree *pai = criar_no(0, esquerda->frequencia + direita->frequencia);

    pai->menor = esquerda->menor;
    if ((unsigned char)direita->menor < (unsigned char)pai->menor) {
        pai->menor = direita->menor;
    }
    pai->esquerda = esquerda;
    pai->direita = direita;
    return pai;
}

// coloca o no na lista, que fica em ordem: quem vem antes fica na frente
t_huffman_tree *inserir_ordenado(t_huffman_tree *lista, t_huffman_tree *novo) {
    if (lista == NULL || vem_antes(novo, lista)) {
        novo->proximo = lista;
        return novo;
    }

    t_huffman_tree *atual = lista;
    while (atual->proximo != NULL && !vem_antes(novo, atual->proximo)) {
        atual = atual->proximo;
    }
    novo->proximo = atual->proximo;
    atual->proximo = novo;
    return lista;
}

t_huffman_tree *montar_lista(int *frequencias) {
    t_huffman_tree *lista = NULL;

    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (frequencias[i] > 0) {
            lista = inserir_ordenado(lista, criar_no(i, frequencias[i]));
        }
    }
    return lista;
}

// junta sempre os dois primeiros da lista ate sobrar so um
t_huffman_tree *construir_arvore(int *frequencias) {
    t_huffman_tree *lista = montar_lista(frequencias);

    while (lista != NULL && lista->proximo != NULL) {
        t_huffman_tree *esquerda = lista;
        t_huffman_tree *direita = lista->proximo;
        lista = direita->proximo;
        lista = inserir_ordenado(lista, juntar_nos(esquerda, direita));
    }
    return lista;
}

// esquerda vira 0 e direita vira 1, o codigo fica pronto quando chega na folha
void gerar_codigos(t_huffman_tree *no, char *caminho, int tamanho, char codigos[][TAM_CODIGO]) {
    if (no == NULL) {
        return;
    }
    if (eh_folha(no)) {
        caminho[tamanho] = '\0';
        strcpy(codigos[(unsigned char)no->simbolo], caminho);
        return;
    }
    caminho[tamanho] = '0';
    gerar_codigos(no->esquerda, caminho, tamanho + 1, codigos);
    caminho[tamanho] = '1';
    gerar_codigos(no->direita, caminho, tamanho + 1, codigos);
}

void calcular_codigos(t_huffman *huffman) {
    char caminho[TAM_CODIGO];

    limpar_codigos(huffman);
    destruir_arvore(huffman->raiz);
    huffman->raiz = construir_arvore(huffman->frequencias);
    if (huffman->raiz == NULL) {
        return;
    }
    if (eh_folha(huffman->raiz)) {
        strcpy(huffman->codigos[(unsigned char)huffman->raiz->simbolo], "0");
    } else {
        gerar_codigos(huffman->raiz, caminho, 0, huffman->codigos);
    }
}

void imprimir_tabela(t_huffman *huffman) {
    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (huffman->codigos[i][0] != '\0') {
            printf("%c com frequencia %d codificado como %s\n",
                   i, huffman->frequencias[i], huffman->codigos[i]);
        }
    }
}
