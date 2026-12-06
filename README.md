# Autor: Guilherme Leonardo Gregorio SC3054497

# Algoritmo de Huffman

Trabalho Prático 06 de Estrutura de Dados.

## Sobre o projeto

Este programa em C implementa a codificação e decodificação de dados utilizando o **Algoritmo de Huffman (`t_huffman`)**. A partir das frequências informadas para cada caractere, o sistema monta a árvore binária ótima usando uma lista encadeada ordenada, gera a tabela de códigos binários de prefixo e calcula as taxas de compactação obtidas.

## Comandos aceitos

* `add <caractere> <frequencia>` — Informa ou atualiza a frequência de um caractere.
* `calc` — Constrói a árvore de Huffman e calcula os códigos binários.
* `print` — Exibe a tabela com cada caractere, sua frequência e seu código binário.
* `cod <texto>` — Exibe a sequência de bits da codificação do texto e as taxas de compactação (em relação a 8 bits e ao mínimo de bits necessários para representar os caracteres).
* `dec <bits>` — Decodifica uma sequência binária de volta para o texto original.
* `clear` — Zera a tabela de frequências, limpa os códigos e libera a árvore atual.
* `exit` — Encerra o programa e libera a memória alocada.

## Como testar

Para compilar e executar no **Linux/macOS**, abra um terminal na pasta do projeto e execute:

```bash
make
./huffman
```

No **Windows**, usando MinGW:

```powershell
mingw32-make
.\huffman.exe
```

Para remover os arquivos compilados:

```bash
make clean
```
