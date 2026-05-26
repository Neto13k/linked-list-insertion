# Lista Encadeada de Produtos

Implementação de uma lista encadeada simples com inserção ordenada em C, desenvolvida como atividade acadêmica para explorar o uso eficiente de estruturas de dados dinâmicas em cenários com grande volume de registros.

## Contexto

Listas com poucos elementos podem ser manipuladas com qualquer técnica sem impacto perceptível. Quando o volume cresce — o problema proposto considera um milhão de registros — a escolha da estrutura passa a importar. Uma lista encadeada permite inserção em qualquer posição sem deslocar elementos, bastando redirecionar ponteiros, o que a torna adequada para manter uma coleção ordenada com inserções frequentes.

## O Problema

Dada uma lista encadeada simples de produtos já ordenada por `codigoBarras`, inserir novos itens mantendo a ordem classificada.

```c
typedef struct Produto {
    char  codigoBarras[20];
    char  descricao[100];
    int   categoria;
    float preco;
} Produto;

typedef struct ListaProduto {
    Produto produto;
    struct ListaProduto *proximoElemento;
} ListaProduto;
```

## Algoritmo

A função `inserirOrdenado` trata três situações:

| Situação | Ação |
|---|---|
| Lista vazia | Novo nó torna-se o único elemento |
| Novo item menor que o primeiro | Novo nó passa a ser o início |
| Posição intermediária ou fim | Percorre com dois ponteiros até encontrar o ponto de inserção |

A busca usa dois ponteiros — `anterior` e `atual` — avançando juntos. Quando o laço para, `anterior` já aponta para o predecessor exato, evitando a necessidade de "voltar" na lista (impossível em listas simplesmente encadeadas).

```
enquanto (atual <> NULO) e (atual^.codigoBarras < novoProduto.codigoBarras) faça
    anterior ← atual
    atual    ← atual^.proximoElemento
fimEnquanto

novoNo^.proximoElemento   ← atual
anterior^.proximoElemento ← novoNo
```

### Por que a função retorna o ponteiro de início?

Em C, ponteiros são passados por valor. Quando a inserção ocorre no início da lista, a modificação do ponteiro precisa ser visível para o chamador — a única forma de garantir isso é retornar o novo início:

```c
lista = inserirOrdenado(lista, novoProduto);
```

## Complexidade

| | Valor |
|---|---|
| Tempo | O(n) por inserção — percorre até n nós no pior caso |
| Espaço extra | O(1) — apenas dois ponteiros auxiliares |

Para um milhão de registros já ordenados com inserções esparsas, esse custo é aceitável. Se o padrão de uso exigir inserções muito frequentes em posições aleatórias, estruturas como árvores binárias de busca (O(log n)) seriam mais adequadas.

## Implementação em C

```c
ListaProduto *inserirOrdenado(ListaProduto *inicioLista, Produto novoProduto) {
    ListaProduto *novoNo = (ListaProduto *)malloc(sizeof(ListaProduto));
    if (novoNo == NULL) {
        fprintf(stderr, "Erro: falha na alocação de memória.\n");
        return inicioLista;
    }
    novoNo->produto = novoProduto;
    novoNo->proximoElemento = NULL;

    if (inicioLista == NULL ||
        strcmp(novoProduto.codigoBarras, inicioLista->produto.codigoBarras) < 0) {
        novoNo->proximoElemento = inicioLista;
        return novoNo;
    }

    ListaProduto *anterior = inicioLista;
    ListaProduto *atual    = inicioLista->proximoElemento;

    while (atual != NULL &&
           strcmp(atual->produto.codigoBarras, novoProduto.codigoBarras) < 0) {
        anterior = atual;
        atual    = atual->proximoElemento;
    }

    novoNo->proximoElemento   = atual;
    anterior->proximoElemento = novoNo;

    return inicioLista;
}
```

### Notas de implementação

- **`strcmp`** — strings em C não suportam operadores relacionais; `strcmp(a, b)` retorna negativo se `a < b`, zero se iguais, positivo se `a > b`.
- **`malloc` com verificação** — toda alocação pode falhar; o retorno `NULL` é tratado antes de qualquer acesso ao ponteiro.
- **Operador `->`** — equivalente ao desreferenciamento `^` do pseudocódigo: `novoNo->produto` é o mesmo que `(*novoNo).produto`.

## Estrutura do Repositório

```
lista-encadeada-produtos/
├── README.md
├── pseudocodigo/
│   └── inserir_ordenado.md
└── c/
    └── lista.c
```

## Como Compilar e Executar

```bash
gcc -o lista c/lista.c
./lista
```

## Autor

**José Hermes**

Projeto desenvolvido para fins acadêmicos.