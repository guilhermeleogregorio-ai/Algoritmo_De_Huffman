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

// retorna 1 se todos os caracteres do texto tem codigo
int texto_tem_codigo(t_huffman *huffman, char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (huffman->codigos[(unsigned char)texto[i]][0] == '\0') {
            return 0;
        }
    }
    return 1;
}

int quantidade_codigos(t_huffman *huffman) {
    int quantidade = 0;

    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (huffman->codigos[i][0] != '\0') {
            quantidade++;
        }
    }
    return quantidade;
}

// minimo de bits para representar essa quantidade de caracteres
int bits_minimos(int quantidade) {
    int bits = 0;
    int combinacoes = 1;

    while (combinacoes < quantidade) {
        combinacoes = combinacoes * 2;
        bits++;
    }
    if (bits == 0) {
        bits = 1;
    }
    return bits;
}

// imprime os bits do texto e retorna quantos bits foram
int imprimir_bits(t_huffman *huffman, char *texto) {
    int total = 0;

    for (int i = 0; texto[i] != '\0'; i++) {
        char *codigo = huffman->codigos[(unsigned char)texto[i]];
        printf("%s", codigo);
        total += strlen(codigo);
    }
    return total;
}

// retorna 0 se o texto estiver vazio ou tiver caractere sem codigo
int codificar(t_huffman *huffman, char *texto) {
    int tamanho = strlen(texto);

    if (tamanho == 0 || !texto_tem_codigo(huffman, texto)) {
        return 0;
    }

    int total_bits = imprimir_bits(huffman, texto);
    int bits_min = bits_minimos(quantidade_codigos(huffman));
    double taxa_8_bits = 100.0 * total_bits / (8 * tamanho);
    double taxa_minima = 100.0 * total_bits / (bits_min * tamanho);

    printf(" %.2f%% %.2f%%\n", taxa_8_bits, taxa_minima);
    return 1;
}

// le os bits a partir de *pos, andando na arvore ate chegar numa folha
// retorna o caractere, ou -1 se os bits forem invalidos ou acabarem no meio de um codigo
int ler_simbolo(t_huffman_tree *raiz, char *bits, int *pos) {
    t_huffman_tree *atual = raiz;

    if (eh_folha(raiz)) {
        if (bits[*pos] != '0') {
            return -1;
        }
        (*pos)++;
        return (unsigned char)raiz->simbolo;
    }

    while (!eh_folha(atual)) {
        if (bits[*pos] == '0') {
            atual = atual->esquerda;
        } else if (bits[*pos] == '1') {
            atual = atual->direita;
        } else {
            return -1;
        }
        if (atual == NULL) {
            return -1;
        }
        (*pos)++;
    }
    return (unsigned char)atual->simbolo;
}

// retorna 0 se os bits forem invalidos
int decodificar(t_huffman *huffman, char *bits, char *saida) {
    int pos = 0;
    int tamanho = 0;

    if (huffman->raiz == NULL) {
        return 0;
    }
    while (bits[pos] != '\0') {
        int simbolo = ler_simbolo(huffman->raiz, bits, &pos);
        if (simbolo < 0) {
            return 0;
        }
        saida[tamanho] = simbolo;
        tamanho++;
    }
    saida[tamanho] = '\0';
    return 1;
}

