#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Produto {
    char codigoBarras[20];
    char descricao[100];
    int  categoria;
    float preco;
} Produto;

typedef struct ListaProduto {
    Produto produto;
    struct ListaProduto *proximoElemento;
} ListaProduto;

ListaProduto *inserirOrdenado(ListaProduto *inicioLista, Produto novoProduto) {
    // 1. Aloca e preenche o novo nó
    ListaProduto *novoNo = (ListaProduto *)malloc(sizeof(ListaProduto));
    if (novoNo == NULL) {
        fprintf(stderr, "Erro: falha na alocação de memória.\n");
        return inicioLista;
    }
    novoNo->produto = novoProduto;
    novoNo->proximoElemento = NULL;

    // 2. Caso especial: lista vazia ou novo item é o menor
    if (inicioLista == NULL ||
        strcmp(novoProduto.codigoBarras, inicioLista->produto.codigoBarras) < 0) {
        novoNo->proximoElemento = inicioLista;
        return novoNo;
    }

    // 3. Percorre para encontrar a posição correta
    ListaProduto *anterior = inicioLista;
    ListaProduto *atual    = inicioLista->proximoElemento;

    while (atual != NULL &&
           strcmp(atual->produto.codigoBarras, novoProduto.codigoBarras) < 0) {
        anterior = atual;
        atual    = atual->proximoElemento;
    }

    // 4. Insere entre anterior e atual
    novoNo->proximoElemento    = atual;
    anterior->proximoElemento  = novoNo;

    return inicioLista;
}