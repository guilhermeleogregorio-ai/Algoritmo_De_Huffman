#ifndef HUFFMAN_H
#define HUFFMAN_H

#define TAM_ALFABETO 256
#define TAM_CODIGO 257

typedef struct no {
    char simbolo;
    char menor;
    int frequencia;
    struct no *esquerda;
    struct no *direita;
    struct no *proximo;
} t_huffman_tree;

typedef struct {
    int frequencias[TAM_ALFABETO];
    char codigos[TAM_ALFABETO][TAM_CODIGO];
    t_huffman_tree *raiz;
} t_huffman;

void iniciar_huffman(t_huffman *huffman);
void zerar_huffman(t_huffman *huffman);
void adicionar_frequencia(t_huffman *huffman, char simbolo, int frequencia);
void calcular_codigos(t_huffman *huffman);
void imprimir_tabela(t_huffman *huffman);
int codificar(t_huffman *huffman, char *texto);
int decodificar(t_huffman *huffman, char *bits, char *saida);


#endif
